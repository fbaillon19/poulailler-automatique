# Retour 0006 — L'horloge se règle au bouton

> **Brief** : [0006](../contexte/briefs/0006-horloge.md) · **Exécutant** : Claude Code (2026-12-23) · **Commits** : `3417323..53fd9d1`, branche `brief-0006`, plus celui de ce retour

H0 à H20 sont satisfaits dans le simulateur. **B1 à B8 et R1 à R3 sont en
attente de l'auteur** : rien n'a été téléversé. L'intégration continue n'a pas
tourné, la branche n'étant pas poussée.

## Critères

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| H0 | satisfait — deux cas : contacts actifs au démarrage de la calibration, et basse vérifiée | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H0` |
| H1 | satisfait — aucun écart, de 2025 à 2099 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H1` |
| H2 | satisfait — 1er juillet et 1er décembre | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H2` |
| H3 | satisfait — les deux nuits ; porte ouverte une seule fois | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H3` |
| H4 | satisfait — porte fermée | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H4` |
| H5 | satisfait — horloge non écrite, dix réglages enregistrés | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H5` |
| H6 | satisfait — trois cas | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H6` |
| H7 | satisfait — 29/02/2028 et 28/02/2027 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H7` |
| H8 | satisfait — horloge intacte | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H8` |
| H9 | satisfait — heure perdue, et horloge figée | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H9` |
| H10 | satisfait — appui de 5,5 s ; écran éteint | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H10` |
| H11 | satisfait — fin de course, alerte | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H11` |
| H12 | satisfait — 2031, 2100, 2000 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H12` |
| H13 | satisfait — 16 caractères, sans débordement | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H13` |
| H14 | satisfait — témoin, et erreur | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H14` |
| H15 | satisfait — trois cas | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H15` |
| H16 | satisfait — voir « Trouvé en chemin », 2 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK H16` |
| H17 | satisfait — les 89 cas des briefs précédents passent ; seul `simulateur.cpp` change de date de départ (15 janvier) | `make -C code/essais` ; `git diff 966dea2 -- code/essais/essais.cpp` | simulateur, Git | `120 cas, 0 échec(s)` ; aucune ligne d'essai retirée |
| H18 | satisfait | voir ci-dessous | simulateur | les deux sorties ci-dessous |
| H19 | satisfait — aucun avertissement ; programme 22 286 puis 24 666 octets sur 30 720 (80,3 %), mémoire vive 607 puis 624 sur 2 048 ; `test_rtc` 11 876 | `pio run -d code -v`, `code/.pio` effacé avant ; puis `test_rtc` comme au [retour 0003](0003-retour-platformio.md) | PlatformIO Core 6.1.19 | code 0 les deux fois, avec `-Werror` |
| H20 | satisfait — `1.4.0` ne reste que dans les deux historiques en commentaire | `grep -rn "1\.4\|v1\.4" code/poulailler_automatique/` | Git | deux lignes `Nouveautés v1.4.0` |
| B1 à B8 | en attente de l'auteur | — | banc | — |
| R1 à R3 | en attente de l'auteur, après la repose | — | porte | — |

La table de H1 est produite par `code/essais/bascules.py`, depuis la base de
fuseaux de Python ; `python3 code/essais/bascules.py | diff - code/essais/bascules.h`
ne montre aucun écart.

### H18 — avant

Les essais du lot sur le programme d'avant (`966dea2`). L'ancien programme
n'ayant pas certains noms que les essais lisent, un fichier les lui prête :

```bash
d=$(mktemp -d)
git archive 53fd9d1 code/essais | tar -x -C "$d"
git archive 966dea2 code/poulailler_automatique | tar -x -C "$d"
cat > "$d/code/essais/avant.cpp" <<'FIN'
// Ce que les essais du brief 0006 attendent et que l'ancien programme n'a pas.
#include <RTClib.h>
int regleJour = 0, regleMois = 0, regleAnnee = 0, regleHeure = 0, regleMinute = 0;
DateTime heureLocale() { return RTC_DS3231().now(); }
FIN
cd "$d/code/essais"
make build/programme.o build/rotary_encoder.o build/simulateur.o build/essais.o
g++ -std=c++17 -Istubs -I. -I../poulailler_automatique -c -o build/avant.o avant.cpp
g++ -std=c++17 -o build/essais build/*.o && ./build/essais
```

`120 cas, 23 échec(s)`, tous parmi les essais H. Les critères qui ont un
« Avant » au brief concordent : H0, H2 en juillet, H3, H4, H9 et H12 pour 2031
échouent ; H11 passe.

```text
ÉCHEC H0   collage acquitté, deux contacts actifs
        attendu : aucun code
        constaté : 20:00:35 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=1 contreButee=0.00s
        attendu : porte fermée à 23 h 15
        constaté : 23:15:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=1 contreButee=0.00s
ÉCHEC H0   collage acquitté, basse vérifiée
        attendu : aucun code
        constaté : 20:00:35 hauteur=46.7cm porteOuverte=1 moteur=0 etat=0 erreur=2
        attendu : porte fermée à 23 h 15
        constaté : 23:15:00 hauteur=46.7cm porteOuverte=1 moteur=0 etat=0 erreur=2
ÉCHEC H1   bascules de 2025 à 2099
        attendu : aucun écart à la table (vu 150)
        constaté : 02:00:00 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC H2   ouverture un 1er juillet
        attendu : porte ouverte à 6 h 42 à l'horloge
        constaté : 06:42:30 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
OK    H2   ouverture un 1er décembre
ÉCHEC H3   nuit du passage à l'heure d'été
        attendu : l'écran passe de 01:59 à 03:00
        constaté : 02:02:00 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC H3   nuit du passage à l'heure d'hiver
        attendu : l'écran passe de 02:59 à 02:00
        constaté : 02:02:00 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : la porte n'a pas bougé
        constaté : 02:02:00 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : ouverte une seule fois
        constaté : 12:00:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC H4   démarrage d'été à 23 h 30
        attendu : porte fermée à la fin de setup()
        constaté : 22:30:16 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC H5   quinze réglages sans tourner
        attendu : réglage 11 (vu 0)
        constaté : 12:00:20 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC H6   réglage d'une heure d'été
        attendu : réglage 11 (vu 0)
        constaté : 12:00:20 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 15 (vu 0)
        constaté : 12:00:23 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 7 (vu 0)
        constaté : 12:00:26 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 2027 (vu 0)
        constaté : 12:00:29 position=4900/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
        attendu : réglage à 14 (vu 0)
        constaté : 12:00:32 position=1700/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
        attendu : réglage à 5 (vu 0)
        constaté : 12:00:36 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : horloge au 15/7/2027 13:5 (vu 15/1/2026 12:0:36)
        constaté : 12:00:36 position=100/8000 porteOuverte=1 moteur=1 etat=1 erreur=0 contreButee=0.00s
        attendu : écran à 14:05 (vu « 12:00 »)
        constaté : 12:00:36 position=200/8000 porteOuverte=1 moteur=1 etat=1 erreur=0 contreButee=0.00s
ÉCHEC H6   réglage juste après minuit
        attendu : réglage 11 (vu 0)
        constaté : 12:00:20 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 1 (vu 0)
        constaté : 12:00:23 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 7 (vu 0)
        constaté : 12:00:26 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 2027 (vu 0)
        constaté : 12:00:29 position=4900/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
        attendu : réglage à 30 (vu 0)
        constaté : 12:00:33 position=1500/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
        attendu : horloge au 30/6/2027 23:30 (vu 15/1/2026 12:0:33)
        constaté : 12:00:33 position=1300/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
ÉCHEC H6   heure inexistante de mars
        attendu : réglage 11 (vu 0)
        constaté : 12:00:20 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 28 (vu 0)
        constaté : 12:00:23 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 3 (vu 0)
        constaté : 12:00:26 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 2027 (vu 0)
        constaté : 12:00:29 position=4900/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
        attendu : réglage à 2 (vu 0)
        constaté : 12:00:32 position=1700/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
        attendu : réglage à 30 (vu 0)
        constaté : 12:00:36 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : horloge au 28/3/2027 2:30 (vu 15/1/2026 12:0:36)
        constaté : 12:00:36 position=100/8000 porteOuverte=1 moteur=1 etat=1 erreur=0 contreButee=0.00s
ÉCHEC H7   31 février 2028
        attendu : réglage 11 (vu 0)
        constaté : 12:00:20 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 31 (vu 0)
        constaté : 12:00:23 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 2 (vu 0)
        constaté : 12:00:26 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 2028 (vu 0)
        constaté : 12:00:29 position=4900/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
        attendu : horloge au 29/2/2028 12:0 (vu 15/1/2026 12:0:30)
        constaté : 12:00:30 position=4300/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
ÉCHEC H7   31 février 2027
        attendu : réglage 11 (vu 0)
        constaté : 12:00:20 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 31 (vu 0)
        constaté : 12:00:23 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 2 (vu 0)
        constaté : 12:00:26 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 2027 (vu 0)
        constaté : 12:00:29 position=4900/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
        attendu : horloge au 28/2/2027 12:0 (vu 15/1/2026 12:0:30)
        constaté : 12:00:30 position=4300/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
ÉCHEC H8   abandon après 30 s
        attendu : réglage 11 (vu 0)
        constaté : 12:00:20 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC H9   heure perdue : réglage
        attendu : réglage 11 (vu 0)
        constaté : 12:00:11 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=3 contreButee=0.00s
        attendu : « Date: 01/01/2027 » (vu « ERR: HORLOGE     »)
        constaté : 12:00:13 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=3 contreButee=0.00s
        attendu : réglage à 1 (vu 0)
        constaté : 12:00:16 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=3 contreButee=0.00s
        attendu : réglage à 1 (vu 0)
        constaté : 12:00:19 position=3100/8000 porteOuverte=1 moteur=1 etat=1 erreur=3 contreButee=0.00s
        attendu : réglage à 2027 (vu 0)
        constaté : 12:00:23 position=6300/8000 porteOuverte=1 moteur=1 etat=1 erreur=3 contreButee=0.00s
        attendu : réglage à 14 (vu 0)
        constaté : 12:00:26 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=3 contreButee=0.00s
        attendu : aucun code
        constaté : 12:00:56 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=3 contreButee=0.00s
        attendu : porte ouverte 30 s après
        constaté : 12:00:56 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=3 contreButee=0.00s
        attendu : lostPower() faux
        constaté : 12:00:56 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=3 contreButee=0.00s
ÉCHEC H9   horloge figée puis réparée : réglage
        attendu : réglage 11 (vu 0)
        constaté : 12:16:02 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=4 contreButee=0.00s
        attendu : réglage à 1 (vu 0)
        constaté : 12:16:05 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=4 contreButee=0.00s
        attendu : réglage à 1 (vu 0)
        constaté : 12:16:08 position=3100/8000 porteOuverte=1 moteur=1 etat=1 erreur=4 contreButee=0.00s
        attendu : réglage à 2027 (vu 0)
        constaté : 12:16:11 position=6300/8000 porteOuverte=1 moteur=1 etat=1 erreur=4 contreButee=0.00s
        attendu : réglage à 14 (vu 0)
        constaté : 12:16:14 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=4 contreButee=0.00s
        attendu : aucun code
        constaté : 12:16:45 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=4 contreButee=0.00s
        attendu : porte ouverte 30 s après
        constaté : 12:16:45 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=4 contreButee=0.00s
OK    H10  appui de 5,5 s
OK    H10  appui de 2 s, écran éteint
OK    H11  appui de 2 s, fins de course
OK    H11  appui de 2 s, alerte
ÉCHEC H12  année 2031
        attendu : aucun code
        constaté : 12:00:13 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=3 contreButee=0.00s
        attendu : porte ouverte à midi
        constaté : 12:00:13 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=3 contreButee=0.00s
OK    H12  année 2100
OK    H12  année 2000
ÉCHEC H13  16 caractères par ligne
        attendu : réglage 11 (vu 0)
        constaté : 12:00:20 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage 11 : lignes de 16 caractères
        constaté : 12:00:22 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC H14  heure perdue, sans tourner
        attendu : réglage 11 (vu 0)
        constaté : 12:00:13 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : la porte ne bouge pas
        constaté : 12:00:19 position=5700/8000 porteOuverte=1 moteur=1 etat=1 erreur=0 contreButee=0.00s
ÉCHEC H14  erreur d'horloge, sans tourner
        attendu : réglage 11 (vu 0)
        constaté : 12:00:11 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=3 contreButee=0.00s
        attendu : la porte ne bouge pas
        constaté : 12:00:17 position=5900/8000 porteOuverte=1 moteur=1 etat=1 erreur=3 contreButee=0.00s
ÉCHEC H15  passer l'heure d'ouverture
        attendu : réglage 11 (vu 0)
        constaté : 07:40:12 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 7 (vu 0)
        constaté : 07:40:15 position=3300/8000 porteOuverte=1 moteur=1 etat=1 erreur=0 contreButee=0.00s
        attendu : réglage à 45 (vu 0)
        constaté : 07:40:19 position=6500/8000 porteOuverte=1 moteur=1 etat=1 erreur=0 contreButee=0.00s
ÉCHEC H15  passer à 23 h 30
        attendu : réglage 11 (vu 0)
        constaté : 07:43:03 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : réglage à 23 (vu 0)
        constaté : 07:43:07 position=4700/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
        attendu : réglage à 30 (vu 0)
        constaté : 07:43:10 position=1500/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=0.00s
ÉCHEC H15  heure perdue, régler midi
        attendu : réglage 11 (vu 0)
        constaté : 12:00:12 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
OK    H16  sans module d'horloge
120 cas, 23 échec(s)
```

### H18 — après

`make -C code/essais` sur `53fd9d1`, code de sortie 0 :

```text
OK    H0   collage acquitté, deux contacts actifs
OK    H0   collage acquitté, basse vérifiée
OK    H1   bascules de 2025 à 2099
OK    H2   ouverture un 1er juillet
OK    H2   ouverture un 1er décembre
OK    H3   nuit du passage à l'heure d'été
OK    H3   nuit du passage à l'heure d'hiver
OK    H4   démarrage d'été à 23 h 30
OK    H5   quinze réglages sans tourner
OK    H6   réglage d'une heure d'été
OK    H6   réglage juste après minuit
OK    H6   heure inexistante de mars
OK    H7   31 février 2028
OK    H7   31 février 2027
OK    H8   abandon après 30 s
OK    H9   heure perdue : réglage
OK    H9   horloge figée puis réparée : réglage
OK    H10  appui de 5,5 s
OK    H10  appui de 2 s, écran éteint
OK    H11  appui de 2 s, fins de course
OK    H11  appui de 2 s, alerte
OK    H12  année 2031
OK    H12  année 2100
OK    H12  année 2000
OK    H13  16 caractères par ligne
OK    H14  heure perdue, sans tourner
OK    H14  erreur d'horloge, sans tourner
OK    H15  passer l'heure d'ouverture
OK    H15  passer à 23 h 30
OK    H15  heure perdue, régler midi
OK    H16  sans module d'horloge
120 cas, 0 échec(s)
```

## Choix d'implémentation

- **Écriture de l'heure** : l'heure d'été n'est retenue que si les deux lectures
  de l'heure saisie tombent en été. Cela donne les deux règles du brief, pour
  l'heure répétée d'octobre et l'heure inexistante de mars.
- **Jour trop grand** : le jour saisi est gardé tant que le mois et l'année
  peuvent changer ; l'écran montre, et l'horloge reçoit, le dernier du mois.
- **Le jour ne boucle pas** : il s'arrête à 1 et à la longueur du mois.

## Trouvé en chemin

Aucun de ces points n'a été corrigé.

1. **Erreur d'horloge pendant les dix premiers réglages** : l'appui de 1,5 s
   saute au réglage de la date, et les changements faits aux dix réglages ne sont
   pas enregistrés. Lu dans le code.
2. **Sans module d'horloge**, l'erreur est permanente : les dix réglages ne
   s'ouvrent jamais. H16 ne peut donc être essayé qu'en entrant dans les réglages
   avant de poser à la main `horlogeAbsente`.
3. **Le sens de l'encodeur** n'est pas vérifié par le simulateur au-delà de ce que
   fait le code existant : le banc le montrera.

## Questions laissées

### 2026-12-23 — intégration continue

Branche poussée par l'auteur, à `d33186f`.
[Exécution 51398739024](https://github.com/fbaillon19/poulailler-automatique/actions/runs/51398739024),
lue par `gh run view --log` : réussie ; programme 24 666 octets, `test_rtc`
11 876, `120 cas, 0 échec(s)`, `0 signalement(s)`. B et R restent en attente.

### 2026-12-23 — téléversement

À la demande de l'auteur, en vue des essais au banc.

- **Téléversé** : le programme de la branche (`e06ac2e`), `pio run -d code -t
  upload --upload-port <port>`, `24666 bytes of flash verified`, code 0.
- **Sauvegarde** de la mémoire de programme d'avant :
  `sauvegarde-nano-avant-0006.hex`, à la racine du dépôt sur le Mac de
  l'auteur, ignorée par Git.
- **Moniteur série**, carte en USB : `v1.5.0`, puis `Timeout fermeture lors
  calibration`, attendu sans alimentation du moteur. Ouverture 7 h 42, heure
  minimum 16 h 00, seuil 20, temporisation 10 min.
- B1 à B8 restent à faire.
