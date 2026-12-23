# Brief 0004 — L'écran pendant une alerte

> **Exécutant** : Claude Code ; M1 par l'auteur
> **Décidé par** : [DECISIONS](../DECISIONS.md), « L'écran montre la porte pendant
> une alerte »
> **Date** : 2026-12-23

## Pourquoi ce lot

Depuis le brief 0001, la porte bouge pendant une alerte, mais le message d'alerte
occupe tout l'écran : un obstacle y passe inaperçu. Une fois allumé, l'écran le
reste aussi jusqu'à l'acquittement. Et le soir, même sans alerte, une porte bloquée
affiche `Ferme dans …`, qui cache `ERR OBSTACLE`.

Cowork a essayé une correction hors du dépôt, avec un simulateur à lui, dont
l'écran n'est pas fourni : elle satisfait S1 à S13 et les 38 cas existants.
⚠️ Rien n'est vérifié sur la carte.

## Périmètre

Un commit par partie :

1. **L'écran pendant une alerte** — le `.ino`, et `code/essais/`.
2. **Les avertissements du compilateur** (Q15) — le `.ino`, `rotary_encoder.cpp` et
   `code/platformio.ini`.

## Exclusions

- **Pas d'autre document que le retour** — [METHODE](../METHODE.md) §3.
- **Ne pas changer l'écran d'une erreur** (codes 1 à 9) : tout étant suspendu, son
  message doit rester entier et allumé.
- **Ne pas changer la LED, l'acquittement, ni ce que fait la porte.**
- **Ne pas allumer l'écran quand une alerte survient** : la LED la signale, et
  l'écran s'use la nuit pour personne.
- **Aucune version de `platformio.ini` ne change.**
- **Téléverser seulement si l'auteur le demande.**

## Spécification

### Partie 1 — L'écran pendant une alerte

| Situation | Ligne 1 | Ligne 2 |
|---|---|---|
| Alerte, mode normal | `ALERTE TENSION` ou `ALERTE LUMIERE` | l'état de la porte, le même que sans alerte |
| Alerte survenue pendant les réglages | le réglage en cours | comme sans alerte |
| Erreur | inchangé | inchangé |

- L'alternance de l'heure et de `Lum:` cesse pendant une alerte. Les précisions
  `Batterie faible` et `Val extreme` disparaissent.
- **L'obstacle passe avant la temporisation** sur la ligne 2, avec ou sans alerte.
  La temporisation repart en effet dès la fermeture lancée : le soir, elle cache
  l'obstacle jusque vers minuit. Seul l'affichage change ; les nouveaux essais de
  fermeture continuent.
- **Chaque ligne du mode normal s'écrit sur 16 caractères exactement**, celle de
  l'heure (13 aujourd'hui) et `Ferme dans 9mn` (15) comprises, et sans
  `lcd.clear()` à chaque rafraîchissement : rien ne doit rester du texte précédent.
- **Le temps restant ne descend pas sous `1mn`.** Aujourd'hui, pendant la dernière
  seconde, le calcul passe sous zéro et affiche un nombre énorme.
- **L'extinction après 30 s** s'applique pendant une alerte, avec ses autres
  conditions inchangées : ni mouvement, ni obstacle, ni temporisation. Une erreur
  l'empêche toujours.
- Ne pas écrire deux fois l'affichage de l'état de la porte.

**Le simulateur** a aujourd'hui un écran muet. Lui donner une grille de deux lignes
de 16 caractères, où `print()` écrase à partir du curseur sans effacer la suite,
comme le vrai ; ainsi un reste de texte se voit. Ce qui dépasse la seizième colonne
est ignoré, mais signalé. Il doit aussi savoir si l'écran est allumé, si la LED
l'est, et compter les `clear()`.

### Partie 2 — Les avertissements

Corriger les quatre avertissements listés au
[retour 0003](../../retours/0003-retour-platformio.md), « Trouvé en chemin », sans
changer le comportement : variables inutilisées supprimées, cas manquants ajoutés
aux `switch`. Pas de `default`, qui cacherait le prochain oubli.

Puis ajouter `-Werror` à `build_src_flags`. ⚠️ Non vérifié. Dans mamoon, la carte
annule une partie de `-Werror` par ses propres options : vérifier la ligne de
compilation avec `pio run -d code -v`.

## Critères d'acceptation

Conditions de départ : celles de `code/essais/`. « Alerte de tension » : 4,3 V
jusqu'à l'alerte, puis 5 V ; écran allumé ensuite par un appui bref s'il est éteint.
Un cas au moins pour chacun de S1 à S13, nommé d'après lui. Les textes sont complétés par des espaces jusqu'à 16 caractères.

| # | Critère | Avant |
|---|---|---|
| S1 | Alerte de tension, porte ouverte : `ALERTE TENSION` et `Porte ouverte`. 31 s plus tard, écran éteint, et la LED change d'état 9 à 11 fois en 10 s | échoue |
| S2 | Lumière à 0 de 12 h 30 à 13 h 02 : `ALERTE LUMIERE` et `Porte ouverte` | échoue |
| S3 | Alerte de tension, lumière à 0 à 17 h : `Ferme dans` à 17 h 05, `Porte fermee` à 17 h 10 min 12 s, écran éteint 40 s après | échoue |
| S4 | Alerte de tension à midi, porte bloquée, appui bref : `Fermeture...`, puis `ERR OBSTACLE` après le délai maximal, écran encore allumé 10 min plus tard ; ligne 1 toujours `ALERTE TENSION` | échoue |
| S5 | Réglages ouverts 50 s après le démarrage, puis alerte de tension, sans autre appui : `Ouv:` en ligne 1, `Tourner encodeur` en ligne 2 | échoue |
| S6 | Année 2000 : `ERR: HORLOGE` et `Heure aberrante`, écran encore allumé 10 min plus tard | passe |
| S7 | Sans code : l'heure et `Lum:` alternent, `Porte ouverte`, écran éteint après 30 s | passe |
| S8 | Alerte de tension acquittée : l'heure ou `Lum:` en ligne 1, aucun reste du mot `TENSION` | passe |
| S9 | Alerte de tension, écran éteint de lui-même : un appui bref le rallume et ne lance pas le moteur | échoue |
| S10 | Porte bloquée à partir de 17 h 05, lumière à 0 dès 17 h, écran allumé à 17 h 12 : `ERR OBSTACLE`, puis pendant une heure seulement `ERR OBSTACLE` ou `Fermeture...`, écran toujours allumé. Deux cas : sans alerte, et avec une alerte de tension | échoue |
| S11 | Alerte de lumière, capteur rétabli, écran allumé à 13 h le lendemain : l'alerte se lève seule, et la ligne 1 montre l'heure ou `Lum:` sans reste, sur ses 16 caractères | passe |
| S12 | Alerte de tension, écran allumé : aucun `clear()` en 10 s | échoue |
| S13 | Fin de temporisation, de 17 h 09 au départ du moteur : la ligne 2 ne montre que `Ferme dans 2mn`, `Ferme dans 1mn` ou `Fermeture...`, sans débordement | échoue |
| S14 | Le retour montre la sortie de S1 à S13 avant la correction, puis après ; les 38 cas existants passent | — |
| S15 | `pio run -d code` ne donne aucun avertissement dans les sources du projet, et `test_rtc` compile ; place prise avant et après | — |
| S16 | Dans une copie jetable, une variable `static` inutilisée ajoutée au `.ino`, puis à `rotary_encoder.cpp` : la compilation échoue les deux fois | — |
| M1 | Programme téléversé, porte en service, entre 9 h et 15 h : l'heure et `Lum:` alternent, un appui bref ferme la porte, un autre l'ouvre, l'écran s'éteint après 30 s. Les réglages s'ouvrent à 1,5 s | l'auteur, à l'œil |

Une alerte ne se provoque pas simplement sur la carte : son affichage n'est vérifié
que par le simulateur, et c'est accepté.

## Point d'arrêt

Après S1 à S16, rendre le retour avec M1 en attente.

## Relecture contradictoire

Sept points le 2026-12-23, dont un bloquant. Cowork a exécuté les critères ajoutés.

| # | Point | Suite |
|---|---|---|
| 1 | Bloquant : le soir, la temporisation cache l'obstacle, même sans alerte | corrigé, avec l'accord de l'auteur le 2026-12-23 : l'obstacle passe devant ; S10 |
| 2 | Alerte de lumière levée seule : un reste possible | corrigé : S11 |
| 3 | Temps restant sous zéro, qui déborde de l'écran | corrigé : S13 |
| 4 | Effacement à chaque rafraîchissement sans critère | corrigé : S12 |
| 5 | L'alerte de S5 | précisé |
| 6 | Critères vérifiés par le simulateur | précisé |
| 7 | Deux simulateurs confondus | précisé |

## Clôture

- [x] Retour commité, intégration continue vérifiée
- [x] `docs/utilisation.md`, `code/CLAUDE.md` et `CHANGELOG.md` à jour (Cowork)
- [x] Point de reprise mis à jour
- [x] Barrière sans signalement sur le `HEAD`

## Bilan

Clôture le 2026-12-23 : S1 à S16 et M1 sont satisfaits, d'après le
[retour](../../retours/0004-retour-ecran-alerte.md). Cowork l'a vérifié avec ses
propres essais sur `e86b3dd` ; l'intégration continue y passe. Aucun écart.
