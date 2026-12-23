# Retour 0001 — La sécurité de la porte

> **Brief** : [0001](../contexte/briefs/0001-securite-porte.md) · **Exécutant** : Claude Code (2026-12-23) · **Commits** : `3e4325f..297f898`, branche `brief-0001`, plus celui de ce retour

E1 à E18 sont satisfaits. **M1 à M3 sont en attente de l'auteur** : rien n'a
été téléversé ni vérifié sur le matériel.

## Critères

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| E1 | satisfait — ouverte à 16 h 05, fermée à 16 h 12, ouverte le lendemain à 7 h 01 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E1` |
| E2 | satisfait — 13,80 s contre la butée avant ; moteur arrêté et porte fermée après | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E2` |
| E3 | satisfait — 52,10 s contre la butée à 60 s avant | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E3` |
| E4 | satisfait — 54,72 s contre la butée à 60 s avant | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E4` |
| E5 | satisfait — moteur encore en marche après 31 s avant ; `ERREUR_OBSTACLE` après | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E5` |
| E6 | satisfait — ouverte à 2 h avant | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E6` |
| E7 | satisfait — rouverte à 23 h 10 avant | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E7` |
| E8 | satisfait — trois démarrages, passait déjà | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E8`, trois cas |
| E9 | satisfait — trois cas | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E9`, trois cas |
| E10 | satisfait — ouverte à 17 h 20 avant | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E10` |
| E11 | satisfait — ouverte à 23 h 02 avant | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E11` |
| E12 | satisfait — l'alerte de tension remplaçait celle de lumière avant | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E12` |
| E13 | satisfait — l'alerte remplaçait l'erreur avant | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E13` |
| E14 | satisfait — pas d'alerte de lumière à 13 h 02 avant | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E14` |
| E15 | satisfait — l'alerte remplaçait l'erreur avant | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E15` |
| E16 | satisfait — avant : seul le démarrage à 2 h avec 0 h 30 échouait | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK E16`, quatre cas |
| E17 | satisfait — les critères notés « échoue » échouent avant, et passent après | voir ci-dessous | simulateur | les deux sorties ci-dessous |
| E18 | satisfait — 19 370 octets avant, 19 618 après (+248), sur 30 720 ; mémoire vive inchangée, 569 octets | `arduino-cli compile --fqbn arduino:avr:nano:cpu=atmega328old --libraries <libs> <croquis>` | `arduino-cli` 1.5.1 de l'IDE, cœur `arduino:avr` 1.8.8, RTClib 2.1.4, LiquidCrystal I2C 1.1.2, Encoder 1.4.4 | « Le croquis utilise 19618 octets (63%) », code 0 |
| M1 | en attente de l'auteur | — | matériel, moteur séparé | — |
| M2 | en attente de l'auteur | — | matériel, moteur séparé | — |
| M3 | en attente de l'auteur | — | matériel, moteur séparé | — |

Pour E18, `Encoder` n'était pas installée : l'archive `Encoder-1.4.4.zip`, déjà
dans le cache de l'IDE (`Arduino15/staging/libraries`), a été extraite dans un
dossier temporaire désigné par `--libraries`. Rien n'a été installé.

### E17 — avant

Les essais définitifs sur le programme d'avant le brief (`75d9528`) :

```bash
d=$(mktemp -d)
git archive 297f898 code/essais | tar -x -C "$d"
git archive 75d9528 code/poulailler_automatique | tar -x -C "$d"
make -C "$d/code/essais"
```

```text
./build/essais
OK    E1   cycle normal
ÉCHEC E2   réglages pendant une fermeture
        attendu : porte fermée 20 s après
        constaté : 12:00:37 position=0/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=13.80s
        attendu : au plus 0,1 s contre la butée
        constaté : 12:00:37 position=0/8000 porteOuverte=1 moteur=1 etat=2 erreur=0 contreButee=13.80s
ÉCHEC E3   appui bref pendant une alerte de tension
        attendu : porte fermée 60 s après
        constaté : 12:02:00 position=0/8000 porteOuverte=1 moteur=1 etat=2 erreur=11 contreButee=52.10s
        attendu : au plus 0,1 s contre la butée
        constaté : 12:02:00 position=0/8000 porteOuverte=1 moteur=1 etat=2 erreur=11 contreButee=52.10s
ÉCHEC E4   alerte de tension pendant une fermeture
        attendu : porte fermée 60 s après
        constaté : 12:02:00 position=0/8000 porteOuverte=1 moteur=1 etat=2 erreur=11 contreButee=54.72s
        attendu : au plus 0,1 s contre la butée
        constaté : 12:02:00 position=0/8000 porteOuverte=1 moteur=1 etat=2 erreur=11 contreButee=54.72s
ÉCHEC E5   porte bloquée pendant une alerte
        attendu : moteur arrêté au délai maximal
        constaté : 12:01:31 position=8000/8000 porteOuverte=1 moteur=1 etat=2 erreur=11 contreButee=0.00s
        attendu : état ERREUR_OBSTACLE
        constaté : 12:01:31 position=8000/8000 porteOuverte=1 moteur=1 etat=2 erreur=11 contreButee=0.00s
ÉCHEC E6   démarrage à 2 h
        attendu : porte fermée à la fin de setup()
        constaté : 02:00:15 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : porte fermée à 6 h 59
        constaté : 06:59:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC E7   démarrage à 23 h 10
        attendu : porte fermée à la fin de setup()
        constaté : 23:10:15 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
OK    E8   démarrage à 6 h 59
OK    E8   démarrage à 12 h
OK    E8   démarrage à 20 h
ÉCHEC E9   horloge perdue et année 2000, à 0 h
        attendu : porte fermée à la fin de setup()
        constaté : 00:00:15 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : porte fermée à 7 h 02
        constaté : 07:02:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=3 contreButee=0.00s
        attendu : porte ouverte après un appui bref
        constaté : 07:02:20 position=0/8000 porteOuverte=1 moteur=1 etat=2 erreur=3 contreButee=12.10s
        attendu : au plus 0,1 s contre la butée
        constaté : 07:02:20 position=0/8000 porteOuverte=1 moteur=1 etat=2 erreur=3 contreButee=12.10s
ÉCHEC E9   année 2000 seule, à 12 h
        attendu : porte fermée à la fin de setup()
        constaté : 12:00:15 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC E9   lostPower() seul, à 12 h
        attendu : porte fermée à la fin de setup()
        constaté : 12:00:15 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC E10  nuit tombée pendant une alerte de tension
        attendu : porte fermée à 17 h 20
        constaté : 17:20:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
ÉCHEC E11  alerte de lumière : fermeture à l'heure maximum
        attendu : porte fermée à 23 h 02
        constaté : 23:02:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=10 contreButee=0.00s
ÉCHEC E12  une baisse de tension n'efface pas l'alerte de lumière
        attendu : erreurActuelle = 10 à chaque passage dans loop()
        constaté : 13:02:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
        attendu : erreurActuelle = 10 à chaque passage dans loop()
        constaté : 16:20:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
        attendu : porte fermée à 23 h 02
        constaté : 23:02:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
ÉCHEC E13  une alerte n'efface pas une erreur d'horloge
        attendu : erreurActuelle = 3 à chaque passage dans loop()
        constaté : 12:01:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
ÉCHEC E14  l'alerte de lumière remplace celle de tension
        attendu : alerte de lumière à 13 h 02
        constaté : 13:02:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
        attendu : porte fermée à 23 h 02
        constaté : 23:02:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
ÉCHEC E15  une alerte n'efface pas une erreur de fins de course
        attendu : erreurActuelle = 1 à chaque passage dans loop()
        constaté : 12:01:00 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=11 contreButee=0.00s
OK    E16  heure maximum à 0 h 30, démarrage à 12 h
OK    E16  heure maximum à 0 h 30, démarrage à 23 h
ÉCHEC E16  heure maximum à 0 h 30, démarrage à 2 h
        attendu : porte fermée à la fin de setup()
        constaté : 02:00:15 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : porte fermée à 6 h 59
        constaté : 06:59:00 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
OK    E16  heure maximum égale à l'ouverture, démarrage à 2 h
23 cas, 16 échec(s)
```

### E17 — après

`make -C code/essais` sur `297f898`, code de sortie 0 :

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
23 cas, 0 échec(s)
```

## Trouvé en chemin

Aucun de ces points n'a été corrigé.

1. **Une horloge qui a perdu l'heure une fois laisse désormais la porte fermée à
   chaque démarrage.** `rtc.lostPower()` reste vrai tant que rien n'appelle
   `rtc.adjust()`, et le programme ne l'appelle jamais (Q4 de
   [REPRISE](../contexte/REPRISE.md)). La remise à l'heure passe donc par un
   autre croquis, par exemple `test_rtc`. La LED clignotant à 0,5 s le signale,
   hors erreur et alerte. C'est conforme à la spécification ; à regarder avant
   de remettre la porte en service. Lu dans le code, non essayé sur le module.
2. **Acquitter l'alerte de lumière avec un capteur toujours en panne** rend la
   main à la lumière : la porte peut se fermer dès l'heure minimum, jusqu'au
   test de 13 h du lendemain. Lu dans le code, non essayé.
3. **L'alerte de lumière n'est pas retenue pendant une erreur** : le test n'a
   lieu qu'à 13 h 00 et 13 h 01. Après acquittement de l'erreur, elle attend le
   lendemain. Lu dans le code, non essayé.
4. **La bibliothèque `Encoder` n'est pas installée dans l'IDE de ce Mac** : à
   installer avant de téléverser depuis celui-ci.
5. **Limites du simulateur** : les entiers y sont plus larges que sur le Nano
   (un débordement ne s'y verrait pas), et le contenu de l'écran, la LED et la
   rotation de l'encodeur ne sont pas vérifiés.
6. **Intégration continue** : le travail `essais` est ajouté, mais n'a jamais
   tourné, la branche n'étant pas poussée. Les essais n'ont pas été compilés
   avec GNU `g++`.
7. **Écart de mesure sur E2** : 13,80 s contre la butée dans ce simulateur, 15 s
   dans le brief. La conclusion est la même.
8. **Glossaire** : « butée » (la fin de course atteinte, moteur encore en
   marche) et « heure fiable » sont employés par le brief et n'y sont pas.

## Questions laissées

### 2026-12-23

- La documentation, `code/CLAUDE.md` (« Il n'y a pas de test automatique » n'est
  plus vrai) et le plan du `README.md` sont à mettre à jour par Cowork à la
  clôture.
- Le point 1 ci-dessus change-t-il la priorité de Q4 ? À l'auteur.

### 2026-12-23, seconde passe — téléversement

À la demande de l'auteur, malgré l'exclusion du brief. Carte en USB, secteur
débranché.

- **Téléversé** : le programme de la branche (`db21b9f`), 19 618 octets,
  `arduino-cli compile … --upload --verify`, code de sortie 0.
- **Chargeur d'amorçage** : la carte répond à 115200 bauds, pas à 57600.
  Le réglage qui convient est `cpu=atmega328` (*ATmega328P*), et non *Old
  Bootloader* comme l'écrivent `code/CLAUDE.md` et E18. La taille du programme
  est la même.
- **Sauvegarde** de la mémoire de programme d'avant, lue par `avrdude` :
  `sauvegarde-nano-2026-12-23.hex`, à la racine du dépôt sur le Mac de
  l'auteur, ignorée par Git.
- **Moniteur série**, 9600 bauds, après redémarrage : fin de course haute
  active, `Timeout fermeture lors calibration` puis arrêt de l'automatique,
  attendu sans alimentation du moteur. Aucun message d'horloge sans
  alimentation. Réglages conservés (ouverture 7 h 42, seuil 20).
- M1 à M3 restent en attente de l'auteur.

### 2026-12-23, troisième passe — critères M, et un bug sur les deux fins de course

#### Critères M

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| M1 | satisfait | — | matériel, constaté par l'auteur | « La fin de course basse arrête bien le moteur, M1 est bon » |
| M2 | satisfait | — | matériel, constaté par l'auteur | « M2 est bon » |
| M3 | satisfait | — | matériel, constaté par l'auteur | « ainsi que M3 » |

#### Bug : « deux capteurs actifs » ne se solde pas au bouton

Signalé par l'auteur le même jour. **Non corrigé.** Le comportement est le même
avec le programme d'avant le brief (`75d9528`) : le brief ne l'a pas introduit.

**Ce que le contrôle cherche à éviter.** La porte ne peut pas être en haut et en
bas à la fois : deux contacts actifs disent un défaut (câblage à la masse,
contact collé, languette accrochée). Le programme ne connaît alors pas la
position, et un mouvement serait cru terminé dès son départ, la fin de course
visée étant déjà active. Un seul contact collé n'est pas détecté (lu dans le
code).

**D'où il vient.** Contrôle présent dès la version 1.4.0, d'abord permanent ;
`aa0a159` (9 février 2026, retour du terrain) l'a limité à l'instant précédant
un mouvement, avec une seconde lecture 3 s après.

**Reproduit** dans le simulateur, porte en haut et deux contacts actifs au
démarrage (programme d'essai jetable, non versionné ; sorties identiques avant
et après le brief) :

| Geste | Constaté |
|---|---|
| Appui de 5,5 s, contacts toujours actifs | l'erreur s'efface, mais le programme est entré dans les réglages au passage des 1,5 s |
| Appui bref ensuite | passe au réglage suivant, la porte ne réagit pas |
| Sortie des réglages, puis appui bref pour bouger la porte | l'erreur revient |
| Contacts réparés, sans rien faire | l'erreur reste |
| Contacts réparés, appui de 5,5 s, puis nuit et heure maximum | **la porte reste ouverte** : `porteOuverte` vaut toujours `false` |
| Appui de 3 s pendant l'erreur | réglages ouverts, cachés par le message d'erreur |

**Causes, lues dans le code.**

1. `processButton` déclenche l'appui long à 1,5 s avant l'appui très long à 5 s :
   acquitter ouvre les réglages. Vaut pour toute erreur ou alerte.
2. L'acquittement efface le code sans relire les fins de course ni recalculer
   `porteOuverte`. Après un échec au démarrage, `porteOuverte` vaut `false` même
   porte ouverte, et la fermeture n'est pas tentée. Vaut aussi, à la lecture,
   après `ERREUR_CAPTEUR_FIN_COURSE_HS`.

Couper et remettre le courant, contacts réparés, relance la calibration (lu dans
le code).

### 2026-12-23, clôture du retour

L'auteur confirme que le bug décrit à la passe précédente est celui qu'il a
observé (« C'est bien ça, tu peux clore le retour »).

État final : E1 à E18 et M1 à M3 satisfaits. Le bug des deux fins de course
reste ouvert, pour un prochain brief. La clôture du brief revient à Cowork.
