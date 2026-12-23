# poulailler

Une porte de poulailler qui s'ouvre et se ferme seule, selon l'heure et la
lumière, commandée par un Arduino Nano. Ce à quoi sert ce dépôt est dit dans
[contexte/INTENTION.md](contexte/INTENTION.md) : c'est le premier document à
lire. Le second est [contexte/REPRISE.md](contexte/REPRISE.md), qui dit où on
en est.

| Pour | Lire |
|---|---|
| se servir de la porte, la régler, comprendre un message | [docs/utilisation.md](docs/utilisation.md) |
| compiler et téléverser le programme | [code/CLAUDE.md](code/CLAUDE.md) |
| câbler | [docs/wiring_guide.md](docs/wiring_guide.md) (en anglais) |
| acheter les composants | [docs/components_list.md](docs/components_list.md) (en anglais) |
| construire la porte | [docs/assembly_guide.md](docs/assembly_guide.md) (en anglais) |
| tester, dépanner | [docs/testing/README.md](docs/testing/README.md) (en anglais) |

Ce qui n'entre pas au dépôt (binaires, documents, photos) vit dans le magasin,
`Projets-Frederic/Poulailler` sur le Google Drive —
[contexte/METHODE.md](contexte/METHODE.md) §2.

Sur GitHub, le dépôt s'appelle `poulailler-automatique`.

## Où est quoi

```tree
poulailler/
├── README.md            ce fichier : le plan du dépôt, et lui seul
├── CLAUDE.md            point d'entrée de Claude Code ; il importe, il n'énonce rien
├── CHANGELOG.md         les versions du programme
├── LICENSE
├── .gitignore           ce qui n'entre jamais dans le dépôt
├── .copier-answers.yml  les réponses au modèle ; ne jamais le modifier à la main
├── contexte/            ce qui concerne le projet entier
│   ├── INTENTION.md     à quoi sert poulailler, ce qui compte comme réussite
│   ├── METHODE.md       comment on écrit, range, travaille
│   ├── GLOSSAIRE.md     un mot, un sens
│   ├── CONTRADICTEUR.md la consigne de la relecture des briefs et des ADR
│   ├── REPRISE.md       où on en est, par quoi reprendre
│   ├── DECISIONS.md     journal des décisions
│   ├── MAGASIN.md       les sous-dossiers du magasin
│   ├── adr/             décisions argumentées
│   ├── briefs/          lots de travail ouverts ; les clos sont dans Git
│   └── gabarits/        gabarits d'ADR, de brief et de retour
├── code/                le programme de l'Arduino
│   ├── CLAUDE.md        règles techniques du composant
│   ├── platformio.ini   la carte et les versions pour compiler
│   ├── essais/          le simulateur et ses essais
│   └── poulailler_automatique/  le croquis et la gestion de l'encodeur
├── docs/                utilisation, câblage, composants, montage
│   └── testing/         procédures d'essai, dépannage, croquis d'essai
├── retours/             retours d'exécution des briefs
├── tools/               la barrière de cohérence
└── .github/             intégration continue, remontée vers le modèle
```

## Vérifier

Depuis la racine, avec Python 3 et sa seule bibliothèque standard :

```bash
python3 tools/coherence.py
python3 -m unittest tools.test_coherence
make -C code/essais          # demande g++
pio run -d code              # demande PlatformIO
```
