# CLAUDE.md — code

Le programme de l'Arduino Nano : les règles techniques de `code`. Le contexte
vient du [CLAUDE.md](../CLAUDE.md) racine.

## Ce qu'il y a

- `poulailler_automatique/poulailler_automatique.ino` — réglages, sécurités,
  affichage, moteur, logique automatique.
- `poulailler_automatique/rotary_encoder.{h,cpp}` — l'encodeur : rotation,
  appuis, passage d'un réglage au suivant.
- `essais/` — le simulateur et ses essais.

L'IDE Arduino impose que le dossier et le fichier `.ino` portent le même nom.
Les broches sont déclarées en tête de ces fichiers ; le câblage qui leur
correspond est dans [wiring_guide.md](../docs/wiring_guide.md).

## Construire et téléverser

Avec l'IDE Arduino. La compilation et le téléversement ont été vérifiés avec son
outil en ligne de commande, `arduino-cli` ; les versions sont dans le
[retour 0001](../retours/0001-retour-securite-porte.md) :

1. Installer par le gestionnaire de bibliothèques : `RTClib` (Adafruit,
   2.0.0 ou plus), `LiquidCrystal_I2C` (Frank de Brabander, 1.1.2 ou plus),
   `Encoder` (Paul Stoffregen, 1.4.0 ou plus).
2. Ouvrir `poulailler_automatique/poulailler_automatique.ino`.
3. Carte *Arduino Nano*, processeur *ATmega328P*, et non *Old Bootloader* : la
   carte montée ne répond pas à ce dernier (constaté le 2026-12-23).
4. Téléverser ; le moniteur série est à 9600 bauds.

⚠️ Au démarrage, la porte bouge : voir
[utilisation.md](../docs/utilisation.md), « Au démarrage ».

## Tester

Le simulateur exécute le vrai programme sur l'ordinateur, avec un Arduino et une
porte simulés ; l'intégration continue le lance à chaque envoi :

```bash
make -C code/essais
```

Il ne vérifie ni l'écran, ni la LED, ni la rotation de l'encodeur, et ses entiers
sont plus larges que ceux du Nano. Les essais sur le matériel :
[docs/testing](../docs/testing/README.md).
