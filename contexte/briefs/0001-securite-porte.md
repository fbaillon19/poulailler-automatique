# Brief 0001 — La sécurité de la porte

> **Exécutant** : Claude Code ; les critères M sont constatés par l'auteur, sur
> le matériel
> **Décidé par** : [DECISIONS](../DECISIONS.md), entrées du 2026-12-23
> **Date** : 2026-12-23

## Pourquoi ce lot

Trois défauts du programme contredisent [INTENTION](../INTENTION.md) : un moteur
peut tourner sans surveillance, une coupure nocturne laisse la porte ouverte, une
alerte suspend la fermeture. Cowork les a reproduits le 2026-12-23 en exécutant
le programme actuel, non modifié, sur un Arduino simulé ; une correction d'essai
a satisfait les critères E1 à E16. ⚠️ Rien n'a été vérifié sur le matériel.

## Périmètre

Dans cet ordre, un commit par partie :

1. **Le simulateur** — `code/essais/`, et son travail dans
   `.github/workflows/ci.yml`.
2. **La surveillance du moteur** (Q1).
3. **Le démarrage pendant les heures de nuit** (Q2).
4. **Les alertes** (Q3).

Les parties 2 à 4 modifient seulement
`code/poulailler_automatique/poulailler_automatique.ino` et les essais. Chacune
apporte dans son commit les essais qu'elle fait passer ; ceux qui passent déjà
vont avec la partie 1. Chacune corrige les commentaires que son changement rend
faux, en-tête du fichier compris.

## Exclusions

- **Rien dans `contexte/`**, ni bilan ni clôture — [METHODE](../METHODE.md) §3.
  Aucun autre `.md` que le retour : Cowork met la documentation à jour à la
  clôture.
- **Ne pas changer ce que fait une erreur** (codes 1 à 9), hors du démarrage :
  elle suspend toujours l'automatique. L'auteur n'a pas tranché ce point —
  [REPRISE](../REPRISE.md), Q10.
- **Ne pas changer la reprise après un obstacle** — Q11, même raison.
- **Ni réglage nouveau, ni adresse EEPROM déplacée, ni numéro de version
  changé** : la porte est en service, ses réglages doivent survivre au
  téléversement.
- **Pas de remaniement** du programme pour le rendre plus facile à essayer : le
  simulateur s'y adapte, pour que ce qui est essayé soit ce qui est téléversé.
- **Ne pas téléverser** : c'est l'auteur qui le fait, pour constater les critères M.

## Spécification

### Partie 1 — Le simulateur

- `make -C code/essais` compile et lance tous les essais avec `g++` (C++17) et la
  bibliothèque standard seule. Tous les essais s'exécutent, même après un échec ;
  chacun affiche son résultat, et le code de sortie est non nul s'il y a au moins
  un échec. Un `code/essais/.gitignore` écarte les fichiers compilés.
- Chaque essai s'exécute dans un processus neuf : le programme garde son état dans
  des variables `static` qu'un essai ne peut pas remettre à zéro.
- Il compile le vrai `.ino` et le vrai `rotary_encoder.cpp`, sans copie modifiée,
  avec des en-têtes de remplacement pour Arduino, `Wire`, `EEPROM`, `RTClib`,
  `LiquidCrystal_I2C` et `Encoder`.
- Il simule le temps (`delay()` le fait avancer), l'horloge, la lumière, la
  tension lue par `readVcc()`, l'appui sur l'encodeur, et une porte dont la
  position suit les broches du moteur et commande les fins de course. Il sait
  bloquer la porte.
- Il mesure **le temps passé moteur en marche contre une butée**, c'est-à-dire
  alors que la fin de course du sens en cours est déjà active. Un passage dans
  `loop()` en laisse toujours quelques millisecondes : d'où la tolérance de 0,1 s
  des critères.

Deux pièges rencontrés : les fonctions du `.ino` sont appelées avant d'être
définies, il faut donc les déclarer avant de l'inclure ; `erreurActuelle` n'a pas
le même type dans les deux fichiers, il faut donc les compiler séparément.

### Partie 2 — La surveillance du moteur

`gererMouvementPorte()` est appelée à **chaque** passage dans `loop()`, quels que
soient `modeActuel`, `erreurActuelle` et `modeAutomatiqueActif`. Un mouvement
commencé se termine donc normalement, à la fin de course ou au délai maximal,
même si une erreur, une alerte ou les réglages surviennent.

### Partie 3 — Le démarrage pendant les heures de nuit

Les heures de nuit sont définies au [glossaire](../GLOSSAIRE.md). Avec *f*
l'heure maximum de fermeture, *o* l'heure d'ouverture et *t* l'heure lue, à la
minute :

- si *f* > *o* : *t* ≥ *f* ou *t* < *o* ;
- si *f* ≤ *o* : *t* ≥ *f* et *t* < *o*. Si *f* = *o*, il n'y a donc pas
  d'heures de nuit.

Dans `calibrerPorteDemarrage()`, une fois la fin de course basse atteinte, lire
l'horloge **à ce moment-là** :

- pendant les heures de nuit, ou si l'heure n'est pas fiable, s'arrêter là : la porte est fermée,
  `porteOuverte` vaut `false`, aucune erreur n'est levée. L'ouverture du matin se
  fait par la logique existante ;
- sinon, ouvrir comme aujourd'hui.

L'heure n'est pas fiable si `rtc.lostPower()` est vrai, ou si `verifierRTC()`
refuse l'année. L'un des deux suffit.

### Partie 4 — Les alertes

- **Une alerte ne suspend plus l'automatique.** Seule une erreur le fait.
- **Pendant `ALERTE_CAPTEUR_LUMIERE`**, la lumière ne ferme plus la porte.
  L'ouverture à l'heure et la fermeture à l'heure maximum restent.
- **Pendant `ALERTE_TENSION_FAIBLE`**, tout continue.
- **Priorité, puisqu'un seul code est gardé** : erreur, puis alerte de lumière,
  puis alerte de tension. Un code n'en remplace jamais un plus prioritaire. Sans
  cela, une baisse de tension effacerait l'alerte de lumière, et un capteur en
  panne refermerait la porte en plein après-midi.
- L'écran, la LED et l'acquittement ne changent pas — [REPRISE](../REPRISE.md),
  Q12.

## Critères d'acceptation

Sauf mention contraire : réglages par défaut, démarrage à 12 h, lumière à 800,
tension à 5 V, porte qui met 8 s à parcourir sa course. Les critères E1 à E16 se
vérifient par `make -C code/essais`, un essai nommé par critère. « Aujourd'hui »
est ce que fait le programme actuel, constaté dans le simulateur de Cowork.

| # | Critère | Aujourd'hui |
|---|---|---|
| E1 | Cycle normal : lumière à 5 dès l'après-midi, porte encore ouverte à 16 h 05, fermée à 16 h 12 ; lumière revenue, ouverte le lendemain à 7 h 01 | passe |
| E2 | Fermeture lancée, puis entrée dans les réglages : moteur arrêté et porte fermée 20 s après, au plus 0,1 s contre la butée | échoue : 15 s contre la butée, le moteur tourne encore |
| E3 | Alerte de tension, écran allumé, appui bref : la porte se ferme et le moteur est arrêté 60 s après, au plus 0,1 s contre la butée | échoue : le moteur tourne encore 10 min après |
| E4 | Alerte de tension survenue pendant une fermeture : même résultat | échoue : le moteur tourne encore |
| E5 | Alerte de tension, fermeture lancée par un appui bref à 12 h, porte bloquée : moteur arrêté au délai maximal, état `ERREUR_OBSTACLE` | échoue |
| E6 | Démarrage à 2 h : porte fermée à la fin de `setup()`, encore fermée à 6 h 59, ouverte à 7 h 02 | échoue : ouverte toute la nuit |
| E7 | Démarrage à 23 h 10 : porte fermée à la fin de `setup()` | échoue : rouverte |
| E8 | Démarrage à 6 h 59 : porte ouverte à 7 h 02. Démarrage à 12 h et à 20 h : porte ouverte à la fin de `setup()` | passe |
| E9 | Horloge non fiable au démarrage, porte fermée à la fin de `setup()` sans erreur levée, dans trois cas : `lostPower()` et année 2000, à 0 h — puis `ERREUR_RTC_ABERRANT`, porte encore fermée à 7 h 02, et un appui bref, écran allumé, l'ouvre ; année 2000 seule, à 12 h ; `lostPower()` seul, à 12 h — puis ouverte à 7 h 02 le lendemain | échoue : rouverte dans les trois cas |
| E10 | Alerte de tension, puis lumière à 0 à 17 h : porte fermée à 17 h 20 | échoue : ouverte à 23 h 30 |
| E11 | Lumière à 0 dès 12 h 30 : alerte de lumière à 13 h 02, porte encore ouverte à 16 h 20, fermée à 23 h 02 | échoue : ouverte à 23 h 30 |
| E12 | Comme E11, avec une baisse de tension après 13 h 02 : l'alerte de lumière reste affichée, mêmes heures | échoue |
| E13 | Horloge aberrante, puis tension basse : `erreurActuelle` garde l'erreur d'horloge à chaque passage dans `loop()`, et rien ne bouge à 23 h | échoue : l'alerte la remplace le temps d'un passage |
| E14 | Alerte de tension à 12 h 01, jamais acquittée, puis lumière à 0 dès 12 h 30 : l'alerte de lumière la remplace à 13 h 02, porte ouverte à 16 h 20, fermée à 23 h 02 | échoue |
| E15 | Deux fins de course actives au démarrage, puis tension basse et lumière à 0 jusqu'à 13 h 03 : `erreurActuelle` garde `ERREUR_CAPTEURS_INCOHERENTS` à chaque passage | échoue |
| E16 | Heure maximum à 0 h 30 : démarrage à 12 h et à 23 h, porte ouverte à la fin de `setup()` ; à 2 h, fermée, et encore fermée à 6 h 59. Heure maximum à 7 h, égale à l'ouverture : démarrage à 2 h, porte ouverte | échoue pour 0 h 30 et un démarrage à 2 h |
| E17 | Le retour montre la sortie de E2 à E7 et de E9 à E16 **avant** leur correction, puis après ; chaque critère noté « échoue » ci-dessus échoue bien avant | — |
| E18 | Le programme compile pour l'Arduino Nano, processeur ATmega328P (Old Bootloader) ; la place prise est donnée avant et après. ⚠️ Commande non vérifiée : `arduino-cli compile --fqbn arduino:avr:nano:cpu=atmega328old code/poulailler_automatique`. Si l'outil manque, marquer E18 « en attente de l'auteur », qui compile avec l'IDE | — |

Les critères M se constatent par l'auteur, avec le nouveau programme, **moteur
séparé du tambour**. Les deux fins de course doivent être libres au départ, porte
tenue à mi-course, et s'actionnent à la main. Au démarrage, actionner la basse
puis la relâcher, et de même la haute, chacune dans son délai maximal ; sauf en
M3, où la basse suffit.

| # | Critère | Vérification |
|---|---|---|
| M1 | Un mouvement lancé, entrer dans les réglages, puis actionner la fin de course attendue : le moteur s'arrête aussitôt | à l'œil |
| M2 | Une **ouverture** lancée, entrer dans les réglages, n'actionner aucune fin de course : le moteur s'arrête au délai maximal d'ouverture, 15 s par défaut. L'ancien programme mettrait plus de 30 s | montre |
| M3 | Entre 12 h et 18 h, horloge à l'heure et LED ne clignotant pas à 0,5 s, sans quoi l'essai ne prouve rien : régler l'heure maximum une heure avant l'heure courante, passer tous les réglages pour enregistrer, couper et remettre le courant, actionner la fin de course basse : le moteur s'arrête et ne repart pas. Remettre ensuite le réglage | à l'œil |

## Point d'arrêt

Après la partie 4 et les critères E, rendre le retour avec M1 à M3 marqués « en
attente de l'auteur ». L'auteur téléverse, moteur séparé, et les constate ; la
porte n'est remise en service qu'ensuite. Claude Code ajoute ses résultats au
retour, dans une passe datée.

## Relecture contradictoire

Passée le 2026-12-23. Verdict : *à corriger avant de partir*, aucun point
bloquant. Les critères ajoutés ont été exécutés dans le simulateur de Cowork.

| # | Point | Suite |
|---|---|---|
| 1 | Priorité des alertes essayée dans un seul sens | corrigé : E14, E15 |
| 2 | Heure maximum après minuit sans critère | corrigé : E16 |
| 3 | Téléversement et critères M se contredisent | corrigé : Exclusions, Point d'arrêt |
| 4 | M2 ne distingue pas l'ancien programme | corrigé : essai sur une ouverture |
| 5 | Conditions de M1 à M3 incomplètes | corrigé |
| 6 | Horloge non fiable au démarrage : la porte s'ouvre la nuit | tranché par l'auteur le 2026-12-23 : la porte reste fermée ; partie 3 et E9 corrigés |
| 7 | Sous alerte, l'écran cache un obstacle et reste allumé | écarté de ce lot, avec l'accord de l'auteur : objet du brief suivant, Q12 |
| 8 | Arrêt au premier échec, contraire au retour demandé | corrigé : partie 1 |
| 9 | État persistant entre deux essais | corrigé : un processus par essai |
| 10 | E5 ne dit pas comment lancer le mouvement | corrigé |
| 11 | Temporisation en cours pendant l'alerte de lumière : cas impossible | corrigé : exigence retirée |
| 12 | E17 et E18 ne se vérifient pas par `make` | corrigé |
| 13 | Périmètre des fichiers et des commentaires | corrigé |
| 14 | Deux documents d'essai oubliés à la clôture | corrigé |
| 15 | Liens durables vers un brief qui quittera l'arbre | corrigé : le journal et le glossaire le citent sans lien |

## Clôture

- [x] Le retour est commité dans `retours/`
- [x] `contexte/REPRISE.md` est à jour
- [x] `docs/utilisation.md`, `docs/testing/software_tests.md`,
  `docs/testing/troubleshooting.md`, `CHANGELOG.md`, `code/CLAUDE.md` et le plan
  du `README.md` sont à jour (Cowork)
- [x] Le glossaire tient les termes signalés par le retour
- [x] La barrière passe sur le `HEAD` commité

## Bilan

Clos le 2026-12-23, sur le [retour](../../retours/0001-retour-securite-porte.md).
E1 à E18 et M1 à M3 sont satisfaits. Cowork a relancé les essais sur `2736972`,
et ses propres essais, écrits à part, passent aussi ; l'intégration continue
passe avec GNU `g++`.

- **Écart au brief** : le programme a été téléversé par Claude Code, à la demande
  de l'auteur, et non par l'auteur.
- **Erreur du brief** : E18 et la documentation donnaient *Old Bootloader* ; la
  carte montée ne répond qu'au réglage *ATmega328P*.
- **Trouvé en chemin** : l'acquittement d'une erreur de fin de course peut laisser
  la porte ouverte la nuit — [REPRISE](../REPRISE.md), Q13.
