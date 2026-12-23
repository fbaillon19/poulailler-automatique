# Retour 0004 — L'écran pendant une alerte

> **Brief** : [0004](../contexte/briefs/0004-ecran-alerte.md) · **Exécutant** : Claude Code (2026-12-23) · **Commits** : `e329880..39becbf`, branche `brief-0004`, plus celui de ce retour

S1 à S16 sont satisfaits. **M1 est en attente de l'auteur** : rien n'a été
téléversé. L'intégration continue n'a pas tourné, la branche n'étant pas
poussée.

## Critères

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| S1 | satisfait — alerte en ligne 1, porte en ligne 2, écran éteint, LED qui clignote | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S1` |
| S2 | satisfait — `ALERTE LUMIERE`, `Porte ouverte` | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S2` |
| S3 | satisfait — temporisation puis porte fermée, écran éteint ensuite | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S3` |
| S4 | satisfait — `Fermeture...` puis `ERR OBSTACLE`, écran allumé | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S4` |
| S5 | satisfait — le réglage reste affiché | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S5` |
| S6 | satisfait — écran d'erreur inchangé (passait déjà) | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S6` |
| S7 | satisfait — inchangé sans code (passait déjà) | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S7` |
| S8 | satisfait — aucun reste après acquittement (passait déjà) | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S8` |
| S9 | satisfait — l'appui rallume sans lancer le moteur | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S9` |
| S10 | satisfait — `ERR OBSTACLE` passe devant la temporisation, deux cas | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S10` |
| S11 | satisfait — aucun reste après levée (passait déjà) | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S11` |
| S12 | satisfait — aucun `clear()` | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S12` |
| S13 | satisfait — ni débordement ni nombre énorme | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK S13` |
| S14 | satisfait — avant : S1 à S5, S9, S10, S12 et S13 échouent ; après : tout passe, les 38 cas existants compris | voir ci-dessous | simulateur | les deux sorties ci-dessous |
| S15 | satisfait — aucun avertissement ; 20 078 octets avant, 20 098 après (+20), mémoire vive 569 ; `test_rtc` 11 876 | `pio run -d code -v`, `code/.pio` effacé avant ; puis `test_rtc` comme au [retour 0003](0003-retour-platformio.md) | PlatformIO Core 6.1.19 | code 0 les deux fois ; `-Werror` sur les lignes de compilation du `.ino` et de `rotary_encoder.cpp` |
| S16 | satisfait | `pio run -d code` dans une copie jetable, `static int inutile_s16;` ajoutée à un fichier | PlatformIO Core 6.1.19 | code 1 les deux fois, `[-Werror=unused-variable]` |
| M1 | en attente de l'auteur | — | matériel | — |

### S14 — avant

Les essais et le simulateur du lot, sur le programme d'avant (`6509960`) :

```bash
d=$(mktemp -d)
git archive 39becbf code/essais | tar -x -C "$d"
git archive 6509960 code/poulailler_automatique | tar -x -C "$d"
make -C "$d/code/essais"
```

```text
./build/essais
OK    E1   cycle normal
OK    E2   réglages pendant une fermeture
OK    E3   appui bref pendant une alerte de tension
OK    E4   alerte de tension pendant une fermeture
OK    E5   porte bloquée pendant une alerte
OK    E6   démarrage à 2 h
OK    E7   démarrage à 23 h 10
OK    E8   démarrage à 6 h 59
OK    E8   démarrage à 12 h
OK    E8   démarrage à 20 h
OK    E9   horloge perdue et année 2000, à 0 h
OK    E9   année 2000 seule, à 12 h
OK    E9   lostPower() seul, à 12 h
OK    E10  nuit tombée pendant une alerte de tension
OK    E11  alerte de lumière : fermeture à l'heure maximum
OK    E12  une baisse de tension n'efface pas l'alerte de lumière
OK    E13  une alerte n'efface pas une erreur d'horloge
OK    E14  l'alerte de lumière remplace celle de tension
OK    E15  une alerte n'efface pas une erreur de fins de course
OK    E16  heure maximum à 0 h 30, démarrage à 12 h
OK    E16  heure maximum à 0 h 30, démarrage à 23 h
OK    E16  heure maximum à 0 h 30, démarrage à 2 h
OK    E16  heure maximum égale à l'ouverture, démarrage à 2 h
OK    A1   basse réparée, porte ouverte
OK    A2   haute réparée, porte fermée
OK    A3   deux fins de course toujours actives
OK    A4   porte débloquée, de jour
OK    A5   porte débloquée, de nuit
OK    A6   porte toujours bloquée
OK    A7   appui sur une alerte de tension
OK    A8   obstacle conservé après une alerte
OK    A9   appui de 3 s pendant une erreur
OK    A10  acquittement pendant une fermeture
OK    A11  erreur d'horloge par-dessus les fins de course
OK    A12  basse réparée, de nuit
OK    A13  horloge figée : la porte reste fermée
OK    A14  erreur survenue dans les réglages
OK    A15  sans code, les réglages s'ouvrent
ÉCHEC S1   alerte de tension : porte, extinction et LED
        attendu : ligne 2 « Porte ouverte    » (vu « Batterie faible  »)
        constaté : 12:01:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
        attendu : écran éteint
        constaté : 12:01:31 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
ÉCHEC S2   alerte de lumière
        attendu : ligne 2 « Porte ouverte    » (vu « Val extreme      »)
        constaté : 13:02:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=10 contreButee=0.00s
ÉCHEC S3   temporisation pendant une alerte
        attendu : ligne 2 « Ferme dans » (vu « Batterie faible  »)
        constaté : 17:05:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
        attendu : ligne 2 « Porte fermee     » (vu « Batterie faible  »)
        constaté : 17:10:12 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=11 contreButee=0.00s
        attendu : écran éteint
        constaté : 17:10:52 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=11 contreButee=0.00s
ÉCHEC S4   obstacle pendant une alerte
        attendu : ligne 2 « Fermeture...     » (vu « Batterie faible  »)
        constaté : 12:01:01 position=8000/8000 porteOuverte=1 moteur=1 etat=2 erreur=11 contreButee=0.00s
        attendu : ligne 2 « ERR OBSTACLE     » (vu « Batterie faible  »)
        constaté : 12:01:32 position=8000/8000 porteOuverte=1 moteur=0 etat=3 erreur=11 contreButee=0.00s
        attendu : ligne 2 « ERR OBSTACLE     » (vu « Batterie faible  »)
        constaté : 12:11:32 position=8000/8000 porteOuverte=1 moteur=0 etat=3 erreur=11 contreButee=0.00s
ÉCHEC S5   alerte pendant les réglages
        attendu : ligne 1 « Ouv: » (vu « ALERTE TENSION   »)
        constaté : 12:01:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
        attendu : ligne 2 « Tourner encodeur » (vu « Batterie faible  »)
        constaté : 12:01:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
OK    S6   erreur d'horloge
OK    S7   sans code
OK    S8   alerte acquittée
ÉCHEC S9   appui sur écran éteint pendant une alerte
        attendu : écran éteint
        constaté : 12:01:31 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
        attendu : moteur jamais lancé
        constaté : 12:01:32 position=6900/8000 porteOuverte=1 moteur=1 etat=2 erreur=11 contreButee=0.00s
ÉCHEC S10  obstacle du soir, sans alerte
        attendu : ligne 2 « ERR OBSTACLE     » (vu « Ferme dans 9mn   »)
        constaté : 17:12:00 position=8000/8000 porteOuverte=1 moteur=0 etat=3 erreur=0 contreButee=0.00s
        attendu : ligne 2 « ERR OBSTACLE » ou « Fermeture... » (vu « Ferme dans 9mn   »)
        constaté : 17:12:00 position=8000/8000 porteOuverte=1 moteur=0 etat=3 erreur=0 contreButee=0.00s
ÉCHEC S10  obstacle du soir, alerte de tension
        attendu : ligne 2 « ERR OBSTACLE     » (vu « Batterie faible  »)
        constaté : 17:12:00 position=8000/8000 porteOuverte=1 moteur=0 etat=3 erreur=11 contreButee=0.00s
        attendu : ligne 2 « ERR OBSTACLE » ou « Fermeture... » (vu « Batterie faible  »)
        constaté : 17:12:00 position=8000/8000 porteOuverte=1 moteur=0 etat=3 erreur=11 contreButee=0.00s
OK    S11  alerte de lumière levée seule
ÉCHEC S12  aucun effacement
        attendu : aucun clear() en 10 s (vu 50)
        constaté : 12:01:10 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
ÉCHEC S13  fin de temporisation
        attendu : ligne 2 : 2mn, 1mn ou Fermeture... (vu « Ferme dans 30744 »)
        constaté : 17:10:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
52 cas, 10 échec(s)
```

### S14 — après

`make -C code/essais` sur `39becbf`, code de sortie 0 :

```text
./build/essais
OK    E1   cycle normal
OK    E2   réglages pendant une fermeture
OK    E3   appui bref pendant une alerte de tension
OK    E4   alerte de tension pendant une fermeture
OK    E5   porte bloquée pendant une alerte
OK    E6   démarrage à 2 h
OK    E7   démarrage à 23 h 10
OK    E8   démarrage à 6 h 59
OK    E8   démarrage à 12 h
OK    E8   démarrage à 20 h
OK    E9   horloge perdue et année 2000, à 0 h
OK    E9   année 2000 seule, à 12 h
OK    E9   lostPower() seul, à 12 h
OK    E10  nuit tombée pendant une alerte de tension
OK    E11  alerte de lumière : fermeture à l'heure maximum
OK    E12  une baisse de tension n'efface pas l'alerte de lumière
OK    E13  une alerte n'efface pas une erreur d'horloge
OK    E14  l'alerte de lumière remplace celle de tension
OK    E15  une alerte n'efface pas une erreur de fins de course
OK    E16  heure maximum à 0 h 30, démarrage à 12 h
OK    E16  heure maximum à 0 h 30, démarrage à 23 h
OK    E16  heure maximum à 0 h 30, démarrage à 2 h
OK    E16  heure maximum égale à l'ouverture, démarrage à 2 h
OK    A1   basse réparée, porte ouverte
OK    A2   haute réparée, porte fermée
OK    A3   deux fins de course toujours actives
OK    A4   porte débloquée, de jour
OK    A5   porte débloquée, de nuit
OK    A6   porte toujours bloquée
OK    A7   appui sur une alerte de tension
OK    A8   obstacle conservé après une alerte
OK    A9   appui de 3 s pendant une erreur
OK    A10  acquittement pendant une fermeture
OK    A11  erreur d'horloge par-dessus les fins de course
OK    A12  basse réparée, de nuit
OK    A13  horloge figée : la porte reste fermée
OK    A14  erreur survenue dans les réglages
OK    A15  sans code, les réglages s'ouvrent
OK    S1   alerte de tension : porte, extinction et LED
OK    S2   alerte de lumière
OK    S3   temporisation pendant une alerte
OK    S4   obstacle pendant une alerte
OK    S5   alerte pendant les réglages
OK    S6   erreur d'horloge
OK    S7   sans code
OK    S8   alerte acquittée
OK    S9   appui sur écran éteint pendant une alerte
OK    S10  obstacle du soir, sans alerte
OK    S10  obstacle du soir, alerte de tension
OK    S11  alerte de lumière levée seule
OK    S12  aucun effacement
OK    S13  fin de temporisation
52 cas, 0 échec(s)
```

## Trouvé en chemin

Aucun de ces points n'a été corrigé.

1. **Réglage du seuil** : avec une lumière à quatre chiffres, la ligne
   `Actuel:` fait 17 caractères. Le dépassement n'est qu'une espace, sans effet
   visible. Lu dans le code.
2. **Écran d'une erreur** : il est toujours effacé et réécrit toutes les 200 ms.
   Exclu du lot.
3. **Obstacle** : l'écran reste allumé tant que l'obstacle n'est pas effacé, la
   nuit comprise, avec ou sans alerte. C'est le comportement demandé par S4 et
   S10.

## Questions laissées

### 2026-12-23

- La documentation est à mettre à jour par Cowork à la clôture.

### 2026-12-23, seconde passe — intégration continue

Branche poussée par l'auteur, à `2af2309`.
[Exécution 51348461525](https://github.com/fbaillon19/poulailler-automatique/actions/runs/51348461525),
lue par `gh run view --log` : trois travaux réussis ; programme 20 098 octets,
`test_rtc` 11 876, `52 cas, 0 échec(s)`, `0 signalement(s)`. M1 reste en
attente.

### 2026-12-23, troisième passe — téléversement

À la demande de l'auteur.

- **Téléversé** : le programme de la branche (`71701d7`), `pio run -d code -t
  upload --upload-port <port>`, `20098 bytes of flash verified`, code 0.
- **Sauvegarde** de la mémoire de programme d'avant :
  `sauvegarde-nano-avant-0004.hex`, à la racine du dépôt sur le Mac de
  l'auteur, ignorée par Git.
- **Moniteur série**, carte en USB : arrêt sur `Timeout fermeture lors
  calibration`, attendu sans alimentation du moteur. Ouverture 7 h 42, seuil
  20, temporisation 10 min.
- M1 reste à faire.

### 2026-12-23, quatrième passe — M1, clôture du retour

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| M1 | satisfait | — | matériel, constaté par l'auteur | « M1 est correct, tout fonctionne comme attendu. » |

État final : S1 à S16 et M1 satisfaits. La clôture du brief revient à Cowork.
