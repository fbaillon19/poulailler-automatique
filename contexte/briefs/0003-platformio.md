# Brief 0003 — Compiler avec PlatformIO

> **Exécutant** : Claude Code ; l'auteur pour le préalable, M1 et M2
> **Décidé par** : [DECISIONS](../DECISIONS.md), « Le projet passera à PlatformIO »
> **Date** : 2026-12-23

## Pourquoi ce lot

Changer l'outil, et lui seul : le programme en service ne change pas d'une ligne.
Ainsi, si la porte se comporte autrement ensuite, on sait d'où cela vient.

## Préalable, par l'auteur

Ajouter au projet le module `platformio` du modèle, depuis le dossier `model`,
sur `main`, dépôt sans modification en attente :

```bash
./equiper.sh ../poulailler --modules platformio --non-interactif
```

Le script montre ce qu'il ajoute, demande un accord et commite. ⚠️ Commande lue
dans le script, non exécutée. Si `.copier-answers.yml` ne cite pas `platformio`,
l'exécutant s'arrête et le signale.

## Périmètre

1. **La configuration** — `code/platformio.ini`.
2. **L'intégration continue** — un travail de plus dans `.github/workflows/ci.yml`.

## Exclusions

- **Aucun changement dans `code/poulailler_automatique/`, `code/essais/` et
  `docs/`**, même pour faire taire un avertissement : il se signale au retour.
- **Pas d'autre document que le retour** — [METHODE](../METHODE.md) §3. Cowork
  réécrit les modes d'emploi à la clôture.
- **Ne pas renommer ni déplacer le croquis** : l'IDE Arduino doit rester
  utilisable en secours.
- **Ne pas porter les essais sur `pio test`** : ils n'ont besoin que de `g++`, et
  les réécrire n'apprendrait rien.
- **Pas d'environnement pour les autres croquis d'essai** : seul `test_rtc` sert
  encore, pour une horloge qui a perdu l'heure.
- **Téléverser seulement si l'auteur le demande.**

## Spécification

### Partie 1 — La configuration

⚠️ Non vérifié : les serveurs de PlatformIO sont inaccessibles depuis
l'environnement de Cowork. À exécuter, et à corriger si besoin en le disant au
retour.

```ini
[platformio]
src_dir = poulailler_automatique

[env:nano]
platform = atmelavr @ 5.3.0
board = nanoatmega328new
framework = arduino
platform_packages =
    platformio/framework-arduino-avr @ <version>
    platformio/toolchain-atmelavr @ <version>
    platformio/tool-avrdude @ <version>
monitor_speed = 9600
build_src_flags = -Wall -Wextra
lib_deps =
    adafruit/RTClib @ 2.1.4
    adafruit/Adafruit BusIO @ 1.17.4
    marcoschwartz/LiquidCrystal_I2C @ 1.1.2
    paulstoffregen/Encoder @ 1.4.4
```

- **La carte** : `nanoatmega328new` est le Nano dont le chargeur répond à 115200
  bauds, comme la carte montée ; `nanoatmega328` est l'ancien, à 57600.
- **Versions exactes**, sans `^`, `~` ni `>=`. `Adafruit BusIO` n'est pas appelée
  par le programme, mais RTClib en dépend : sans la nommer, sa version flotterait.
  1.17.4 est celle d'almanach ; si le programme en service a été compilé avec une
  autre, prendre cette autre et le dire.
- **LiquidCrystal_I2C** : la 1.1.2 est celle du programme en service (retour 0001) ;
  almanach a la 1.1.4. On garde la première pour ne changer que l'outil.
- **`platform_packages`** : la plateforme 5.3.0 demande son cadre, son compilateur
  et `avrdude` avec `~`, donc sans les figer. Compiler une première fois sans ces
  lignes, lire les versions installées avec `pio pkg list -d code`, puis les
  écrire.
- **Avertissements** : montrés, pas bloquants, puisqu'on ne corrige rien ici. Les
  lister au retour.

`test_rtc` se compile avec la même configuration, en changeant de dossier source.
Toutes les commandes se lancent depuis la racine du dépôt ; les variables demandent
des chemins absolus :

```bash
PLATFORMIO_SRC_DIR="$PWD/docs/testing/test_codes/test_rtc" \
PLATFORMIO_BUILD_DIR="$PWD/code/.pio/build_test_rtc" pio run -d code
```

Le second dossier évite de mêler les deux programmes. ⚠️ Quand il règle l'horloge,
ce croquis lui donne **l'heure de sa compilation** : une compilation gardée en
mémoire donnerait une heure passée. Avant un téléversement, il faut donc vider ce
dossier (`-t clean`, avec les mêmes variables).

Pendant une compilation, PlatformIO écrit un fichier `.ino.cpp` à côté du croquis,
et le supprime à la fin. Après une interruption, le supprimer s'il reste : il
gênerait l'IDE.

### Partie 2 — L'intégration continue

Un travail `programme`, qui installe `platformio==6.1.19`, comme mamoon, puis
compile le programme et `test_rtc`. Un échec de compilation doit faire échouer le
travail : ne pas passer la sortie dans un `tee` sans `set -o pipefail`.

## Critères d'acceptation

| # | Critère | Vérification |
|---|---|---|
| P1 | Le programme compile | `pio run -d code`, code 0 ; place prise, à côté de celle que donne `arduino-cli` sur le même commit |
| P2 | Toutes les versions sont exactes | contenu de `platformio.ini`, et `pio pkg list -d code` : plateforme, cadre, compilateur, `avrdude` et quatre bibliothèques, tous aux versions écrites, sans autre bibliothèque téléchargée |
| P3 | `test_rtc` compile, puis le programme de nouveau, avec la même place qu'en P1 | la commande de la partie 1, puis `pio run -d code` |
| P4 | Compiler ne laisse aucune trace dans Git | `git status --short` vide après P1 et P3 |
| P5 | L'IDE reste utilisable | `arduino-cli compile` comme au retour 0002, après P1 : code 0 |
| P6 | Le programme et les essais n'ont pas changé | `git diff --stat` depuis le début du lot : ni `code/poulailler_automatique/`, ni `code/essais/`, ni `docs/` ; `make -C code/essais` : 38 cas, 0 échec |
| P7 | Une erreur de compilation est vue | dans une copie jetable, une ligne fausse ajoutée au `.ino` du programme, puis, séparément, à `test_rtc.ino` : les commandes du travail `programme` sortent en échec les deux fois |
| P8 | L'intégration continue passe | sur GitHub, une fois la branche poussée par l'auteur ; « en attente » au retour |

M1 et M2 se font entre 9 h et 15 h, porte et moteur en place. ⚠️ La porte bouge à
chaque mise sous tension : voir [utilisation](../../docs/utilisation.md), « Au
démarrage ». Le téléversement se fait carte en USB et secteur débranché ; les
constats, une fois le secteur rétabli.

| # | Critère | Vérification |
|---|---|---|
| M1 | L'auteur relève les dix réglages à l'écran, par appuis brefs, avant le téléversement par `pio run -d code -t upload`, puis après : les dix sont identiques | à l'écran, valeurs portées au retour |
| M2 | L'écran s'affiche bien ; un appui bref ferme la porte, un autre l'ouvre, et elle s'arrête aux deux fins de course | à l'œil |

**Si M1 ou M2 échoue**, revenir au programme en service : téléverser le même commit
avec `arduino-cli`, comme au retour 0002, et remettre les réglages relevés.

## Point d'arrêt

Si P1 échoue avec ces versions, essayer au plus une version voisine de l'élément
en cause ; au-delà, s'arrêter et rendre ce qui a été constaté. Après P1 à P7,
rendre le retour, avec P8, M1 et M2 en attente.

## Relecture contradictoire

Neuf points le 2026-12-23, dont un bloquant ; tous corrigés, aucun ne relevait de
l'auteur.

| # | Point | Suite |
|---|---|---|
| 1 | Bloquant : le moniteur série ne montre pas tous les réglages | M1 se lit à l'écran |
| 2 | LiquidCrystal_I2C : deux versions demandées | 1.1.2 |
| 3 | Cadre et compilateur non figés | `platform_packages`, P2 |
| 4 | La porte bouge pendant M1 et M2 | plage horaire, alimentation |
| 5 | Pas de retour en arrière | ajouté après M2 |
| 6 | Rôle de `test_rtc` trop large | précisé |
| 7 | Fichier temporaire à côté du croquis | signalé |
| 8 | Dossier de départ des commandes | tout depuis la racine |
| 9 | P7 n'éprouvait pas `test_rtc` | ajouté |

Vérifiés au registre de PlatformIO par le contradicteur : la carte, et les noms et
versions des quatre bibliothèques.

## Clôture

- [x] Retour commité, P8 vérifié sur GitHub
- [x] `code/CLAUDE.md`, `docs/utilisation.md`, `docs/testing/README.md`,
  `docs/testing/test_codes/README.md` et `README.md` décrivent PlatformIO (Cowork)
- [x] `contexte/REPRISE.md` à jour
- [x] Barrière sans signalement sur le `HEAD`

## Bilan

Lot achevé le 2026-12-23 : P1 à P8, M1 et M2 satisfaits, selon le
[retour](../../retours/0003-retour-platformio.md). L'intégration continue passe
aussi sur `adb0969`, après fusion.

Deux corrections au brief, faites par l'exécutant : `Adafruit BusIO` est en 1.16.2,
celle du programme en service, et s'écrit avant RTClib, sans quoi une seconde
version est téléchargée. Restent quatre avertissements du compilateur —
[REPRISE](../REPRISE.md), Q15.
