# Retour 0002 — L'acquittement et les fins de course

> **Brief** : [0002](../contexte/briefs/0002-acquittement-fins-de-course.md) · **Exécutant** : Claude Code (2026-12-23) · **Commits** : `3fa0df5..261171f`, branche `brief-0002`, plus celui de ce retour

A1 à A17 sont satisfaits. **M1 et M2 ne sont pas faits** : rien n'a été
téléversé ni vérifié sur le matériel.

## Critères

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| A1 | satisfait — porte reconnue ouverte, fermée à 17 h 20 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A1` |
| A2 | satisfait — porte reconnue fermée, ouverte à 7 h 02 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A2` |
| A3 | satisfait — `ERREUR_CAPTEURS_INCOHERENTS`, moteur jamais lancé | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A3` |
| A4 | satisfait — porte ouverte 20 s après | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A4` |
| A5 | satisfait — porte fermée, puis ouverte à 7 h 02 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A5` |
| A6 | satisfait — moteur 30 s, puis `ERREUR_CAPTEUR_FIN_COURSE_HS` | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A6` |
| A7 | satisfait — appui de 3 s sans effet, alerte acquittée sans mouvement | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A7` |
| A8 | satisfait — `ERREUR_OBSTACLE` conservé | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A8` |
| A9 | satisfait — erreur conservée, pas de réglages | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A9` |
| A10 | satisfait — la fermeture se termine | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A10` |
| A11 | satisfait — comme A1 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A11` |
| A12 | satisfait — porte fermée de nuit, ouverte à 7 h 02 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A12` |
| A13 | satisfait — porte fermée, et encore 10 min après | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A13` |
| A14 | satisfait — sorti des réglages, moteur jamais lancé | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A14` |
| A15 | satisfait — réglages ouverts ; les cas E1 à E16 passent | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK A15` |
| A16 | satisfait — A1 à A14 échouent avant, A15 passait, tout passe après | voir ci-dessous | simulateur | les deux sorties ci-dessous |
| A17 | satisfait — 19 618 octets avant, 20 078 après (+460), sur 30 720 ; mémoire vive inchangée, 569 octets | `arduino-cli compile --fqbn arduino:avr:nano:cpu=atmega328 --libraries <libs> <croquis>` | outils et bibliothèques du [retour 0001](0001-retour-securite-porte.md) | « Le croquis utilise 20078 octets (65%) », code 0 |
| M1 | non fait | — | matériel | — |
| M2 | non fait | — | matériel | — |

### A16 — avant

Les essais définitifs sur le programme d'avant le brief (`20ccebc`) :

```bash
d=$(mktemp -d)
git archive 261171f code/essais | tar -x -C "$d"
git archive 20ccebc code/poulailler_automatique | tar -x -C "$d"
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
ÉCHEC A1   basse réparée, porte ouverte
        attendu : pas de réglages
        constaté : 12:00:07 position=8000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : porteOuverte vrai
        constaté : 12:00:07 position=8000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : porte fermée à 17 h 20
        constaté : 17:20:00 position=8000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A2   haute réparée, porte fermée
        attendu : pas de réglages
        constaté : 12:00:07 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A3   deux fins de course toujours actives
        attendu : ERREUR_CAPTEURS_INCOHERENTS
        constaté : 12:00:09 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : pas de réglages
        constaté : 12:00:09 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A4   porte débloquée, de jour
        attendu : porte ouverte 20 s après
        constaté : 12:00:57 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A5   porte débloquée, de nuit
        attendu : porte fermée 20 s après
        constaté : 02:00:57 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : porte fermée à 6 h 59
        constaté : 06:59:00 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A6   porte toujours bloquée
        attendu : moteur en marche 30 s (constaté 0 ms)
        constaté : 12:01:12 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : ERREUR_CAPTEUR_FIN_COURSE_HS
        constaté : 12:01:12 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : modeAutomatiqueActif faux
        constaté : 12:01:12 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A7   appui sur une alerte de tension
        attendu : pas de réglages
        constaté : 12:01:03 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=11 contreButee=0.00s
        attendu : pas de réglages
        constaté : 12:01:08 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A8   obstacle conservé après une alerte
        attendu : etatActuel vaut encore ERREUR_OBSTACLE
        constaté : 12:01:05 position=3900/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A9   appui de 3 s pendant une erreur
        attendu : pas de réglages
        constaté : 12:00:05 position=4000/8000 porteOuverte=0 moteur=0 etat=0 erreur=1 contreButee=0.00s
ÉCHEC A10  acquittement pendant une fermeture
        attendu : pas de réglages
        constaté : 12:00:40 position=0/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A11  erreur d'horloge par-dessus les fins de course
        attendu : pas de réglages
        constaté : 12:00:07 position=8000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : porteOuverte vrai
        constaté : 12:00:07 position=8000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : porte fermée à 17 h 20
        constaté : 17:20:00 position=8000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A12  basse réparée, de nuit
        attendu : porte fermée 20 s après
        constaté : 02:00:27 position=8000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : porte fermée à 6 h 59
        constaté : 06:59:00 position=8000/8000 porteOuverte=0 moteur=0 etat=0 erreur=0 contreButee=0.00s
ÉCHEC A13  horloge figée : la porte reste fermée
        attendu : porte fermée 20 s après
        constaté : 12:00:49 position=3900/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
        attendu : porte fermée 10 min plus tard
        constaté : 12:00:49 position=3900/8000 porteOuverte=1 moteur=0 etat=0 erreur=4 contreButee=0.00s
ÉCHEC A14  erreur survenue dans les réglages
        attendu : pas de réglages
        constaté : 12:00:22 position=8000/8000 porteOuverte=1 moteur=0 etat=0 erreur=0 contreButee=0.00s
OK    A15  sans code, les réglages s'ouvrent
38 cas, 14 échec(s)
```

### A16 — après

`make -C code/essais` sur `261171f`, code de sortie 0 :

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
38 cas, 0 échec(s)
```

## Trouvé en chemin

Aucun de ces points n'a été corrigé ; tous sont lus dans le code, non essayés.

1. **Horloge toujours figée après l'acquittement** : l'automatique est réactivée
   avec l'heure figée, jusqu'à ce que l'erreur revienne. Si l'heure figée est
   celle de l'ouverture ou de la fermeture maximale, la porte suit, y compris
   après une calibration qui venait de la laisser fermée.
2. **Réglages quittés sans enregistrement** : les valeurs déjà tournées restent
   en mémoire jusqu'au redémarrage, comme après les 30 s d'inactivité.
3. **Calibration en échec** : `porteOuverte` garde sa valeur d'avant. L'erreur
   suspend l'automatique, et l'acquittement suivant relit les fins de course.
4. **Une seule fin de course collée** reste non détectée ; après acquittement,
   sa lecture est crue.
5. **Messages série** : la calibration s'annonce « au démarrage » même lancée
   par un acquittement.

## Questions laissées

### 2026-12-23

- La documentation est à mettre à jour par Cowork à la clôture.

### 2026-12-23, seconde passe — téléversement

À la demande de l'auteur.

- **Téléversé** : le programme de la branche (`7f8e441`), 20 078 octets,
  `arduino-cli compile … cpu=atmega328 --upload --verify`, code de sortie 0.
- **Sauvegarde** de la mémoire de programme d'avant :
  `sauvegarde-nano-avant-0002.hex`, à la racine du dépôt sur le Mac de
  l'auteur, ignorée par Git.
- **Moniteur série**, carte en USB : fin de course haute active, `Timeout
  fermeture lors calibration` puis arrêt de l'automatique, attendu sans
  alimentation du moteur. Réglages conservés (ouverture 7 h 42, seuil 20).
- M1 et M2 restent à faire.

### 2026-12-23, troisième passe — critères M, clôture du retour

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| M1 | satisfait | — | matériel, constaté par l'auteur | « M1 et M2 sont tous les deux corrects et fonctionnent tel qu'attendu. » |
| M2 | satisfait | — | matériel, constaté par l'auteur | la même phrase |

État final : A1 à A17, M1 et M2 satisfaits. La clôture du brief revient à
Cowork.
