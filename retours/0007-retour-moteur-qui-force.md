# Retour 0007 — Le moteur qui force s'arrête

> **Brief** : [0007](../contexte/briefs/0007-moteur-qui-force.md) · **Exécutant** : Claude Code (2026-12-24) · **Commits** : `becc003..74acc34`, branche `brief-0007`, plus celui de ce retour

M1 à M17 sont satisfaits dans le simulateur. **D1 à D8 et R1 à R3 sont en
attente de l'auteur** : rien n'a été téléversé. ⚠️ Rien n'a tourné sur un vrai
capteur. L'intégration continue n'a pas tourné, la branche n'étant pas poussée.

## Critères

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| M1 | satisfait — arrêt, `ERR MOTEUR FORCE`, porte crue ouverte | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M1` |
| M2 | satisfait — les deux bornes de durée, puis porte fermée à 1 h 15 sans code | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M2` |
| M3 | satisfait — démarrage de 450 ms, pointes de 200 et 500 ms | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M3` |
| M4 | satisfait — cycle complet ; troisième essai jusqu'au délai | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M4` |
| M5 | satisfait — alerte, porte ouverte puis fermée ; aucun code capteur rebranché | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M5` |
| M6 | satisfait — porte fermée | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M6` |
| M7 | satisfait — 9 V, fil débranché, 9 V à l'arrêt | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M7` |
| M8 | satisfait — trois cas ; écran non rafraîchi moteur en marche, moins de 0,3 s contre la butée | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M8` |
| M9 | satisfait — pannes brèves, panne longue, et bus lâché entre l'interrogation et la lecture | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M9` |
| M10 | satisfait — comme M1 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M10` |
| M11 | satisfait — onze cas : chaque texte, et les six valeurs du relevé | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M11` |
| M12 | satisfait — quatre cas | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M12` |
| M13 | satisfait — les 120 cas passent ; changements admis à S8, S10, S11 ; voir « Choix », dernier point, pour l'appareil d'essai | `make -C code/essais` ; `git diff 24e8783 -- code/essais/essais.cpp` | simulateur, Git | `0 échec(s)` ; aucune assertion retirée hors S8, S10, S11 |
| M14 | satisfait — les 37 cas P1 à P26 à 8,5 et 9,5 cm/s, délais à 8 s ; P21 garde ses 30 s | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK M14` |
| M15 | satisfait | voir ci-dessous | simulateur | les deux sorties ci-dessous |
| M16 | satisfait — aucun avertissement ; programme 24 666 puis 26 496 octets sur 30 720 (86,2 %), mémoire vive 624 puis 676 sur 2 048 ; `test_rtc` 11 876 | `pio run -d code -v`, `code/.pio` effacé avant ; puis `test_rtc` comme au [retour 0003](0003-retour-platformio.md) | PlatformIO Core 6.1.19 | code 0 les deux fois, avec `-Werror` |
| M17 | satisfait — `Poulailler v1.6` ; `1.5.0` ne reste que dans les deux historiques en commentaire | `grep -rn "1\.5\.0\|v1\.5" code/poulailler_automatique/` | Git | deux lignes `Nouveautés v1.5.0` |
| D1 à D8 | en attente de l'auteur | — | banc | — |
| R1 à R3 | en attente de l'auteur, après la repose | — | porte | — |

### M15 — avant

Les essais du lot sur le programme d'avant (`24e8783`), 28 échecs :

```bash
d=$(mktemp -d)
git archive 74acc34 code/essais | tar -x -C "$d"
git archive 24e8783 code/poulailler_automatique code/essais/programme.cpp | tar -x -C "$d"
make -C "$d/code/essais"
```

```text
ÉCHEC M1   ouverture, haute muette
ÉCHEC M2   porte bloquée à l'heure maximum
ÉCHEC M3   courant de démarrage de 450 ms
ÉCHEC M3   pointe de 500 ms
ÉCHEC M4   capteur à 0x8000 : porte bloquée
ÉCHEC M5   capteur absent puis rebranché
ÉCHEC M7   9 V en marche
ÉCHEC M7   fil de mesure débranché
ÉCHEC M10  courant négatif
ÉCHEC M11  calibration : vérification, descente, montée
ÉCHEC M11  calibration : basse collée
ÉCHEC M11  calibration avec de la corde à reprendre
ÉCHEC M11  remontée
ÉCHEC M11  redescente avant une erreur
ÉCHEC M11  relevé de 5 mA
ÉCHEC M11  relevé de 45 mA à 9 V
ÉCHEC M11  relevé de 320 mA
ÉCHEC M11  relevé de 819 mA
ÉCHEC M11  capteur absent, puis alerte acquittée
ÉCHEC M11  tour de la ligne 1, sans relevé
ÉCHEC M12  tension après courant
ÉCHEC M12  alerte de tension du relevé acquittée
ÉCHEC M8   bus coincé pendant une fermeture
ÉCHEC M8   bus libéré après 3 s
ÉCHEC M8   bus coincé dès la mise sous tension
ÉCHEC M9   vingt pannes de bus de 1 s
ÉCHEC M9   panne de bus de 5 min
ÉCHEC M9   bus lâché pendant une lecture de l'heure
191 cas, 28 échec(s)
```

Les cas M qui passent aussi avant ne demandent rien de nouveau à l'ancien
programme : un capteur qu'il ignore ne le gêne pas.

### M15 — après

`make -C code/essais` sur `74acc34`, code de sortie 0 (lignes M, et le total) :

```text
OK    M1   ouverture, haute muette
OK    M2   porte bloquée à l'heure maximum
OK    M3   courant de démarrage de 450 ms
OK    M3   pointe de 200 ms
OK    M3   pointe de 500 ms
OK    M4   capteur à 0x8000 : un cycle
OK    M4   capteur à 0x8000 : porte bloquée
OK    M5   capteur absent puis rebranché
OK    M6   capteur perdu pendant une fermeture
OK    M7   9 V en marche
OK    M7   fil de mesure débranché
OK    M7   9 V moteur arrêté seulement
OK    M10  courant négatif
OK    M11  calibration : vérification, descente, montée
OK    M11  calibration : basse collée
OK    M11  calibration avec de la corde à reprendre
OK    M11  remontée
OK    M11  redescente avant une erreur
OK    M11  relevé de 5 mA
OK    M11  relevé de 45 mA à 9 V
OK    M11  relevé de 320 mA
OK    M11  relevé de 819 mA
OK    M11  capteur absent, puis alerte acquittée
OK    M11  tour de la ligne 1, sans relevé
OK    M12  tension après courant
OK    M12  courant après tension
OK    M12  une erreur reste une erreur
OK    M12  alerte de tension du relevé acquittée
OK    M8   bus coincé pendant une fermeture
OK    M8   bus libéré après 3 s
OK    M8   bus coincé dès la mise sous tension
OK    M9   vingt pannes de bus de 1 s
OK    M9   panne de bus de 5 min
OK    M9   bus lâché pendant une lecture de l'heure
OK    M14  … 37 cas, ceux de P1 à P26
191 cas, 0 échec(s)
```

### Les essais mordent-ils ?

Douze sabotages du programme, un à la fois, sur une copie ; chacun fait échouer
au moins un cas : sans délai de garde, écran non suspendu, heure non vérifiée,
sans valeur absolue, courant écouté en calibration, jamais ignoré après deux
arrêts, sans les 500 ms de démarrage, sans les 300 ms, sans arrêt en remontée
(deux formes), sans alerte du 12 V, alerte de courant jamais levée. Deux d'entre
eux passaient d'abord : les essais ont été renforcés (`74acc34`).

Les calculs sur 32 bits **ne sont pas vérifiables au simulateur**, dont les
entiers sont plus larges : ils n'ont été que relus.

## Choix d'implémentation

- **Calibration** : le courant y est ignoré tant qu'un mouvement de calibration
  est attendu.
- **Compte des arrêts** : remis à zéro à la fin de course confirmée ou au délai
  d'une ouverture ou d'une fermeture, calibration comprise. Une remontée ne le
  change pas, ni l'arrêt d'une porte qui remonte.
- **Configuration du capteur** : faite avant d'alimenter le moteur, à chaque mise
  en marche, y compris la vérification de la basse, la redescente et la reprise
  après la relecture. Ces deux premières ne mesurent rien, mais peuvent lever
  l'alerte.
- **Appareil d'essai** : les essais lisent l'heure sans passer par le bus ; les
  délais de la porte de l'auteur sont réglables ; le simulateur compte aussi,
  pour cette porte, le temps contre les butées.

## Trouvé en chemin

Aucun de ces points n'a été corrigé.

1. **Seules les lectures de l'heure sont protégées**, comme le demande le brief.
   `rtc.lostPower()` rend une valeur quelconque sur un bus coincé, et un
   `rtc.adjust()` qui échoue ne se voit pas.
2. **Bus coincé à la mise sous tension** : `rtc.begin()` échoue, et l'horloge est
   tenue pour absente jusqu'à la remise sous tension, même si le bus se libère.
3. **Sans capteur, l'alerte revient à chaque mouvement** après son acquittement ;
   tant qu'elle est là, l'appui de 1,5 s n'ouvre pas les réglages, comme pour les
   autres alertes.

## Questions laissées

### 2026-12-24 — à la remise

L'intégration continue reste à faire tourner, après l'envoi de la branche. D1 à
D8 et R1 à R3 restent à faire.

### 2026-12-24 — intégration continue

Branche poussée par l'auteur, à `bb7e2e9`.
[Exécution 51639814625](https://github.com/fbaillon19/poulailler-automatique/actions/runs/51639814625),
lue par `gh run view --log` : réussie ; programme 26 496 octets, `test_rtc`
11 876, `191 cas, 0 échec(s)`, `0 signalement(s)`. D et R restent en attente.
