# CLAUDE.md — code

Le programme de l'Arduino Nano : les règles techniques de `code`. Le contexte
vient du [CLAUDE.md](../CLAUDE.md) racine.

## Ce qu'il y a

- `poulailler_automatique/poulailler_automatique.ino` — réglages, sécurités,
  affichage, moteur, logique automatique.
- `poulailler_automatique/rotary_encoder.{h,cpp}` — l'encodeur : rotation,
  appuis, passage d'un réglage au suivant.
- `essais/` — le simulateur et ses essais.
- `platformio.ini` — la carte, et les versions de tout ce qui sert à compiler.

L'IDE Arduino impose que le dossier et le fichier `.ino` portent le même nom.
Les broches sont déclarées en tête de ces fichiers ; le câblage qui leur
correspond est dans [wiring_guide.md](../docs/wiring_guide.md).

## Construire et téléverser

Avec PlatformIO 6.1, depuis la racine du dépôt :

```bash
pio run -d code                    # compiler
pio run -d code -t upload          # téléverser
pio device monitor -d code         # moniteur série ; redémarre sans doute la carte
```

- **Les versions sont figées** dans `platformio.ini`, bibliothèques, cadre et
  compilateur compris. En changer se décide, et se vérifie avec
  `pio pkg list -d code`.
- **`Adafruit BusIO` s'écrit avant RTClib**, sans quoi une seconde version est
  téléchargée.
- **La carte montée** répond à 115200 bauds : c'est `nanoatmega328new`, et non
  `nanoatmega328`.
- **Un avertissement dans nos sources fait échouer la compilation** (`-Werror`).
- Un fichier `.ino.cpp` resté après une compilation interrompue se supprime.
- L'intégration continue compile le programme et `test_rtc` à chaque envoi.

**`test_rtc`** ne sert plus qu'à diagnostiquer le module : l'heure se règle au bouton
([utilisation](../docs/utilisation.md)). ⚠️ À une horloge qui a perdu l'heure, il donne
celle de sa compilation, l'été une heure de trop :
vider d'abord son dossier, puis compiler et téléverser d'un trait.

```bash
export PLATFORMIO_SRC_DIR="$PWD/docs/testing/test_codes/test_rtc"
export PLATFORMIO_BUILD_DIR="$PWD/code/.pio/build_test_rtc"
pio run -d code -t clean && pio run -d code -t upload
unset PLATFORMIO_SRC_DIR PLATFORMIO_BUILD_DIR
pio run -d code -t upload          # remettre le programme
```

⚠️ Ces cinq lignes n'ont pas été exécutées à la suite ; la compilation seule l'a
été ([retour 0003](../retours/0003-retour-platformio.md)). Sans le `unset`, la
dernière commande téléverserait de nouveau `test_rtc`.

**En secours, l'IDE Arduino** compile le même croquis : carte *Arduino Nano*,
processeur *ATmega328P*, et non *Old Bootloader* ; bibliothèques aux versions de
`platformio.ini`.

⚠️ Au démarrage, la porte bouge : voir
[utilisation.md](../docs/utilisation.md), « Au démarrage ».

## Tester

Le simulateur exécute le vrai programme sur l'ordinateur, avec un Arduino et une
porte simulés ; l'intégration continue le lance à chaque envoi :

```bash
make -C code/essais
```

Il montre aussi l'écran, caractère par caractère, et la LED. Ses entiers sont plus larges que ceux du Nano. Les essais sur le matériel :
[docs/testing](../docs/testing/README.md).
