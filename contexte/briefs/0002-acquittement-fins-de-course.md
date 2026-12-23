# Brief 0002 — L'acquittement et les fins de course

> **Exécutant** : Claude Code, puis l'auteur pour M1 et M2
> **Décidé par** : le [journal](../DECISIONS.md) du 2026-12-23, sur l'acquittement
> **Date** : 2026-12-23

## Pourquoi ce lot

Après une erreur de fin de course, l'appui de 5 s peut laisser la porte ouverte
toute la nuit, et il ouvre les réglages au passage. Les causes sont dans le
[retour 0001](../../retours/0001-retour-securite-porte.md), troisième passe.
Une correction d'essai satisfait A1 à A15 dans le simulateur de Cowork ;
⚠️ matériel non vérifié.

## Périmètre

Deux parties, donc deux commits, chacun avec les essais qu'il fait passer :

1. **L'appui de 1,5 s pendant une erreur ou une alerte.**
2. **L'acquittement d'une erreur.**

Fichiers : `poulailler_automatique.ino`, `rotary_encoder.cpp` et
`rotary_encoder.h` dans `code/poulailler_automatique/`, et `code/essais/`.
Corriger les commentaires que le changement rend faux.

## Exclusions

- **Dans la documentation, seul le retour s'écrit** : le reste revient à Cowork —
  [METHODE](../METHODE.md) §3.
- **Ne pas changer ce qui se passe avant l'acquittement** : une erreur suspend
  toujours l'automatique — [REPRISE](../REPRISE.md), Q10.
- **Ne pas changer les messages de l'écran** — Q12, objet d'un autre brief.
- **Ne pas passer à PlatformIO** : c'est le brief suivant, séparé pour savoir ce
  qui change quoi.
- **Garder les réglages enregistrés et leurs adresses**, ainsi que la version
  affichée : la porte est en service.
- **Ne pas téléverser sans demande de l'auteur.**

## Spécification

### Partie 1 — L'appui de 1,5 s

Tant que `erreurActuelle` n'est pas nul, erreur ou alerte, l'appui de 1,5 s, écran
allumé, ne fait rien : ni réglages, ni effacement d'un obstacle. Écran éteint, il
le rallume, comme aujourd'hui. Sans code, il ne change pas.

Acquitter ne passe donc plus par les réglages. En contrepartie, on n'y entre plus
sans avoir acquitté ; le message d'erreur ou d'alerte les cachait déjà.

### Partie 2 — L'acquittement d'une erreur

L'appui de 5 s efface le code et réactive l'automatique, comme aujourd'hui. Pour
une **alerte**, il ne fait rien d'autre. Pour une **erreur**, quel qu'en soit le
code — une erreur d'horloge a pu remplacer une erreur de fin de course —, il sort
des réglages sans les enregistrer s'ils étaient ouverts, puis applique la première
ligne qui convient :

| Situation | Action |
|---|---|
| Un mouvement est en cours | rien : il se termine sous la surveillance normale |
| Seule la haute est active, pendant les heures de nuit, avec une heure fiable | relancer `calibrerPorteDemarrage()` : la porte se ferme et le reste |
| Une seule fin de course active, dans tout autre cas | `porteOuverte` prend la valeur qu'elle indique, `etatActuel` vaut `ARRET`, le moteur ne bouge pas |
| Aucune active | relancer `calibrerPorteDemarrage()` : fermeture, puis ouverture seulement hors des heures de nuit et avec une heure fiable |
| Les deux actives | `ERREUR_CAPTEURS_INCOHERENTS`, sans mouvement ; `calibrerPorteDemarrage()` le fait déjà |

- **Après `ERREUR_RTC_FIGE`, l'heure n'est pas fiable**, même si `lostPower()` et
  l'année disent le contraire. La calibration lancée par cet acquittement doit en
  tenir compte : elle ferme et n'ouvre pas.
- **Effacer le code et réactiver l'automatique se font avant** d'appeler la
  calibration. Dans l'autre ordre, on effacerait l'erreur qu'elle vient de lever.
- Après la calibration, effacer l'écran et remettre `derniereActivite` à jour,
  comme le fait `setup()`.
- La calibration bloque `loop()` pendant toute sa durée. C'est accepté : elle
  surveille elle-même le moteur et ses délais.

Deux limites sont acceptées. Porte en bas en pleine journée, elle attend un appui
bref ou l'ouverture du lendemain. Porte en haut avec une horloge toujours en
panne, elle ne bouge pas, car la fermer en plein jour laisserait les poules
dehors ; l'erreur revient, et ce cas reste à Q10.

## Critères d'acceptation

Conditions de départ : celles de `code/essais/`. « Acquitter » veut dire : écran
allumé, appui de 5,5 s. Les durées « après » se comptent depuis le passage des 5 s.
`make -C code/essais` lance un cas au moins pour chacun des critères A1 à A15. La
dernière colonne vient du simulateur de Cowork.

| # | Critère | Avant |
|---|---|---|
| A1 | Porte en haut, deux fins de course actives au démarrage ; la basse est réparée, acquitter : aucun code, pas de réglages, moteur jamais lancé, `porteOuverte` vrai. Lumière à 0 à 17 h : fermée à 17 h 20 | échoue |
| A2 | De même porte en bas, la haute réparée : `porteOuverte` faux, moteur jamais lancé, pas de réglages ; le lendemain, fermée à 6 h 59 et ouverte à 7 h 02 | échoue |
| A3 | Deux fins de course toujours actives, acquitter : `ERREUR_CAPTEURS_INCOHERENTS`, moteur jamais lancé, pas de réglages | échoue |
| A4 | Porte bloquée à mi-course au démarrage, `ERREUR_CAPTEUR_FIN_COURSE_HS` ; débloquée, acquitter : porte ouverte 20 s après, aucun code | échoue |
| A5 | Comme A4, démarrage à 2 h : porte fermée 20 s après et à 6 h 59, puis ouverte à 7 h 02 | échoue |
| A6 | Comme A4, toujours bloquée : le moteur tourne 30 s, puis `ERREUR_CAPTEUR_FIN_COURSE_HS`, moteur arrêté et `modeAutomatiqueActif` faux 35 s après | échoue |
| A7 | Alerte de tension, porte ouverte, tension revenue à 5 V. Appui de 3 s : pas de réglages, l'alerte reste. Acquitter : aucun code, pas de réglages, moteur jamais lancé | échoue |
| A8 | Porte arrêtée à mi-course par un obstacle, puis alerte de tension, tension revenue ; acquitter : aucun code, moteur jamais lancé, `etatActuel` vaut encore `ERREUR_OBSTACLE` | échoue |
| A9 | Deux fins de course actives, appui de 3 s : pas de réglages, l'erreur reste | échoue |
| A10 | Fermeture lancée, puis année 2000 : erreur d'horloge, moteur en marche. L'année revenue, acquitter avant la fin de la course : la fermeture se termine et la porte reste fermée 20 s après, pas de réglages | échoue |
| A11 | Comme A1, mais une année 2000 remplace l'erreur par `ERREUR_RTC_ABERRANT`. L'année revenue et la fin de course basse réparée : même résultat que A1 | échoue |
| A12 | Comme A1, démarrage et acquittement à 2 h : porte fermée 20 s après et à 6 h 59, ouverte à 7 h 02 | échoue |
| A13 | Porte arrêtée à mi-course par un obstacle à 12 h, puis horloge figée jusqu'à `ERREUR_RTC_FIGE` ; débloquée, acquitter : porte fermée 20 s après, et encore 10 min plus tard | échoue |
| A14 | Erreur d'horloge survenue dans les réglages, porte ouverte ; l'année revenue, acquitter : aucun code, sorti des réglages, moteur jamais lancé | échoue |
| A15 | Sans erreur ni alerte, appui de 1,6 s, écran allumé : réglages ouverts. Tous les essais du brief 0001 passent encore | passe |
| A16 | Le retour montre la sortie de A1 à A15 avant la correction, puis après | — |
| A17 | Le programme compile pour la carte montée, avec les outils et les bibliothèques du retour 0001, et `cpu=atmega328` ; place prise avant et après | — |

L'auteur fait M1 et M2 **entre 9 h et 15 h, horloge à l'heure**, moteur détaché du
tambour, porte calée à mi-course. Aucune fin de course n'est active au départ ; il
les actionne du doigt.

| # | Critère | Vérification |
|---|---|---|
| M1 | Mettre sous tension en tenant les deux fins de course : `ERR: CAPTEURS`. Ne garder que la haute, appui de 5 s : le moteur ne tourne pas, les réglages ne s'ouvrent pas, l'écran affiche `Porte ouverte` | à l'œil |
| M2 | De même en relâchant les deux avant l'appui : le moteur part en fermeture. Actionner la basse puis la relâcher : il s'arrête, puis repart en ouverture. Actionner la haute : il s'arrête | à l'œil |

## Point d'arrêt

Une fois A1 à A17 satisfaits, rendre le retour ; M1 et M2 y figurent comme non
faits. La porte ne reprend son service qu'après eux, et leurs résultats
s'ajoutent au retour dans une passe datée.

## Relecture contradictoire

Un point bloquant, neuf autres ; le contradicteur demandait de corriger avant de
confier le brief (2026-12-23). Les critères ajoutés ont été exécutés par Cowork.

| # | Point | Suite |
|---|---|---|
| 1 | Bloquant : acquitter la nuit, porte en haut, la laisse ouverte | corrigé, avec l'accord de l'auteur le 2026-12-23 : elle se ferme ; A12 |
| 2 | Horloge figée : la calibration peut ouvrir la nuit | corrigé : A13 |
| 3 | L'effacement d'un obstacle n'a pas de critère | corrigé : A8 |
| 4 | A6 satisfait par un acquittement sans effet | corrigé : durée du moteur ; ordre précisé |
| 5 | M1 peut échouer le soir | corrigé : plage horaire |
| 6 | Porte en bas en pleine journée : elle attend | limite acceptée et écrite : l'auteur est devant la porte |
| 7 | Erreur survenue dans les réglages | corrigé : A14 |
| 8 | L'écran après la calibration | corrigé |
| 9 | Origine des durées, tension de A7 | corrigé |
| 10 | `troubleshooting.md` oublié à la clôture | corrigé |

## Clôture

- [x] Retour commité
- [x] `contexte/REPRISE.md` à jour
- [x] Documentation à jour (Cowork) : `CHANGELOG.md`, `docs/utilisation.md`, et
  dans `docs/testing/` les essais logiciels et le dépannage
- [x] Glossaire : termes signalés par le retour
- [x] Barrière sans signalement sur le `HEAD`

## Bilan

Lot terminé le 2026-12-23, d'après le
[retour](../../retours/0002-retour-acquittement-fins-de-course.md) : les dix-sept
critères A, puis M1 et M2. Vérifié à part par Cowork sur `87aaa5f`, avec ses
propres essais ; l'intégration continue passe.

Le programme a été téléversé à la demande de l'auteur. Reste trouvé en chemin :
une horloge encore figée peut rouvrir la porte après l'acquittement —
[REPRISE](../REPRISE.md), Q10.
