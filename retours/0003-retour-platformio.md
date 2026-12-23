# Retour 0003 — Compiler avec PlatformIO

> **Brief** : [0003](../contexte/briefs/0003-platformio.md) · **Exécutant** : Claude Code (2026-12-23) · **Commits** : `3d41ad9..6be19ae`, branche `brief-0003`, plus celui de ce retour

P1 à P7 sont satisfaits. **P8, M1 et M2 sont en attente.** Rien n'a été
téléversé. Le préalable était fait : `.copier-answers.yml` cite `platformio`.

## Critères

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| P1 | satisfait — 20 078 octets et 569 de mémoire vive, les mêmes valeurs qu'`arduino-cli` sur ce commit | `pio run -d code`, `code/.pio` effacé avant | PlatformIO Core 6.1.19, macOS | `Flash: … used 20078 bytes`, `SUCCESS`, code 0 |
| P2 | satisfait | `pio pkg list -d code` | idem | ci-dessous |
| P3 | satisfait — `test_rtc` : 11 876 octets, sans avertissement ; puis le programme : 20 078 | `PLATFORMIO_SRC_DIR="$PWD/docs/testing/test_codes/test_rtc" PLATFORMIO_BUILD_DIR="$PWD/code/.pio/build_test_rtc" pio run -d code`, puis `pio run -d code` | idem | code 0 les deux fois |
| P4 | satisfait — aucun `.ino.cpp` ne reste | `git status --short` après P1 et P3 | Git | vide |
| P5 | satisfait — 20 078 octets | `arduino-cli compile --fqbn arduino:avr:nano:cpu=atmega328 --libraries <libs> code/poulailler_automatique` | outils et bibliothèques du [retour 0001](0001-retour-securite-porte.md) | code 0 |
| P6 | satisfait — seuls `ci.yml` et `code/platformio.ini` changent | `git diff --stat e47274f` ; `make -C code/essais` | Git, simulateur | 2 fichiers, 40 insertions ; `38 cas, 0 échec(s)` |
| P7 | satisfait | les deux commandes du travail `programme`, dans une copie jetable avec `ligne fausse;` ajoutée à la fin d'un fichier | PlatformIO Core 6.1.19 | ci-dessous |
| P8 | en attente : la branche n'est pas poussée | — | GitHub | — |
| M1 | en attente de l'auteur | — | matériel | — |
| M2 | en attente de l'auteur | — | matériel | — |

### P2

```text
Platform atmelavr @ 5.3.0 (required: atmelavr @ 5.3.0)
├── framework-arduino-avr @ 5.4.0 (required: platformio/framework-arduino-avr @ 5.4.0)
├── tool-avrdude @ 1.60300.200527 (required: platformio/tool-avrdude @ 1.60300.200527)
└── toolchain-atmelavr @ 1.70300.191015 (required: platformio/toolchain-atmelavr @ 1.70300.191015)

Libraries
├── Adafruit BusIO @ 1.16.2 (required: adafruit/Adafruit BusIO @ 1.16.2)
├── Encoder @ 1.4.4 (required: paulstoffregen/Encoder @ 1.4.4)
├── LiquidCrystal_I2C @ 1.1.2 (required: marcoschwartz/LiquidCrystal_I2C @ 1.1.2)
└── RTClib @ 2.1.4 (required: adafruit/RTClib @ 2.1.4)
```

### P7

| Ligne fausse dans | Programme | `test_rtc` |
|---|---|---|
| `poulailler_automatique.ino` | code 1, `error: 'ligne' does not name a type` | code 0 |
| `test_rtc.ino` | code 0 | code 1, même erreur |

## Écarts à la configuration proposée

- **`Adafruit BusIO` 1.16.2 et non 1.17.4** : c'est celle du programme en
  service, lue par `arduino-cli compile -v`.
- **`BusIO` écrite avant RTClib.** Dans l'ordre du brief, essayé avec 1.16.2,
  la dépendance sans version de RTClib faisait télécharger aussi la 1.17.4, ce
  que P2 refuse.
- **`tool-avrdude` 1.60300.200527**, dans la série que demande la plateforme.

## Trouvé en chemin

Aucun de ces points n'a été corrigé.

1. **Quatre avertissements** dans le programme, avec `-Wall -Wextra` :
   - `poulailler_automatique.ino:738` : `AUCUNE_ERREUR` non traité dans un
     `switch` ;
   - `rotary_encoder.cpp:260` : `MODE_NORMAL` non traité dans un `switch` ;
   - `rotary_encoder.cpp:47` : `lastPosition` inutilisée ;
   - `rotary_encoder.cpp:50` : `lastButtonState` inutilisée.
2. **Deux PlatformIO Core sur ce Mac** : la 6.1.19 employée se dit plus ancienne
   qu'une 6.2.0 déjà passée.
3. **Cadre et `avrdude` diffèrent de ceux de l'IDE** (`framework-arduino-avr`
   5.4.0 et `avrdude` 6.3 ici ; cœur 1.8.8 et `avrdude` 8.0 là). La taille est
   identique ; les binaires n'ont pas été comparés.

## Questions laissées

### 2026-12-23

- Les modes d'emploi sont à réécrire par Cowork à la clôture.

### 2026-12-23, seconde passe — téléversement

À la demande de l'auteur, qui dit avoir relevé les réglages avant.

- **Téléversé** : le programme de la branche (`2cedce9`), `pio run -d code -t
  upload --upload-port <port>`, `20078 bytes of flash verified`, code 0.
- **Sauvegarde** de la mémoire de programme d'avant :
  `sauvegarde-nano-avant-0003.hex`, à la racine du dépôt sur le Mac de
  l'auteur, ignorée par Git. La première lecture a échoué, la liaison USB
  s'étant coupée (`Device not configured`) ; la seconde a réussi.
- **Moniteur série**, carte en USB : même déroulé qu'au
  [retour 0002](0002-retour-acquittement-fins-de-course.md), arrêt sur
  `Timeout fermeture lors calibration`, attendu sans alimentation du moteur.
  Ouverture 7 h 42, seuil 20, temporisation 10 min.
- M1 (les dix réglages relus) et M2 restent à faire.

### 2026-12-23, troisième passe — critères M

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| M1 | satisfait — les dix réglages identiques avant et après | — | écran, relevé par l'auteur | ci-dessous |
| M2 | satisfait | — | matériel, constaté par l'auteur | « M1 et M2 sont corrects, les dix réglages sont identiques. » |

Réglages relevés par l'auteur (« 7:42, 16:00, 22:30, 20, 10, 15, 15 »), dans
l'ordre des écrans :

| Réglage | Valeur |
|---|---|
| Heure et minute d'ouverture | 7:42 |
| Heure et minute minimales de fermeture | 16:00 |
| Heure et minute maximales de fermeture | 22:30 |
| Seuil de lumière | 20 |
| Temporisation | 10 min |
| Délai maximal d'ouverture | 15 s |
| Délai maximal de fermeture | 15 s |

Reste P8 : l'intégration continue, une fois la branche poussée.

### 2026-12-23, quatrième passe — P8, clôture du retour

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| P8 | satisfait — sur `2cedce9`, poussé par l'auteur ; les commits suivants n'ajoutent qu'à ce retour | `gh run view 51325624272 --log` | [GitHub Actions](https://github.com/fbaillon19/poulailler-automatique/actions/runs/51325624272) | trois travaux réussis ; `20078 bytes`, `test_rtc` 11 876, `38 cas, 0 échec(s)`, `0 signalement(s)` |

État final : P1 à P8, M1 et M2 satisfaits. La clôture du brief revient à Cowork.

GitHub annote les trois travaux : `actions/checkout@v4` et
`actions/setup-python@v5` visent Node.js 20, déprécié. Non corrigé.
