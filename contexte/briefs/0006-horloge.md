# Brief 0006 — L'horloge se règle au bouton

> **Exécutant** : Claude Code, sur la branche du brief 0005 clos ou fusionné ; puis
> l'auteur, au banc
> **Décidé par** : [DECISIONS](../DECISIONS.md), entrée sur l'heure d'été
> **Date** : 2026-12-23

## Pourquoi ce lot

Remettre l'horloge à l'heure demande aujourd'hui de déposer l'appareil (Q4). Ce lot
suit le [brief 0005](0005-pannes-la-nuit.md), et porte les essais au banc des deux.

La règle de bascule ci-dessous a été vérifiée par Cowork heure par heure, de 2025 à
2099, contre la base de fuseaux de Python pour Paris : aucun écart. ⚠️ Le reste n'a
pas été essayé.

## Périmètre

0. **Un reste du brief 0005** — un commit.
1. **L'heure d'été** — un commit.
2. **Les réglages de date et d'heure** — un commit.
3. **La version 1.5.0** — un commit : écran de démarrage, message série, en-têtes.

Fichiers : `code/poulailler_automatique/`, `code/essais/`.

## Exclusions

- **Dans la documentation, le retour seul** — [METHODE](../METHODE.md) §3.
- **Ne pas déplacer les dix réglages ni leurs adresses EEPROM**, et ne rien y ajouter :
  la date et l'heure vivent dans l'horloge.
- **Ne pas toucher à `test_rtc`** : il ne servira plus qu'à diagnostiquer le module.
- **Pas de réglage pour débrayer l'heure d'été** : si la loi change, le programme
  change.

## Spécification

### Partie 0 — Une erreur acquittée trop tôt

Fin de course collée par le gel, erreur acquittée : la vérification échoue et relève
l'erreur, qui ne s'efface plus seule au dégel. La porte reste ouverte la nuit. Les
erreurs que lèvent `redescendreEtSignaler()` et le début de
`calibrerPorteDemarrage()`, les deux fins de course actives, doivent aussi se lever
seules (`erreurSeLeveSeule`). Celles d'un délai dépassé pendant la calibration, non.

### Partie 1 — L'heure d'été

**L'horloge garde l'heure d'hiver toute l'année** (UTC + 1). Le programme en déduit
**l'heure locale** : une heure de plus en été. Rien n'est réécrit dans l'horloge au
changement d'heure, ce qui évite de le faire deux fois après une coupure.

L'été va du dernier dimanche de mars à 2 h au dernier dimanche d'octobre à 2 h, ces
deux heures étant lues en heure d'hiver.

- **Tout ce qui décide ou affiche** prend l'heure locale : ouverture, heure minimum,
  heures de nuit, test du capteur de lumière à 13 h, écran.
- **La surveillance de l'horloge** (année, horloge figée) lit l'heure brute.
- **Les années admises** vont de 2025 à 2099, au lieu de 2030.

L'horloge montée est aujourd'hui à l'heure d'hiver : rien à convertir.

**Les essais existants** partent du 15 juin (`simulateur.cpp`) : leur heure locale
avancerait d'une heure. Les faire partir du 15 janvier ; c'est le seul changement
admis chez eux.

### Partie 2 — Les réglages de date et d'heure

Cinq réglages suivent le dixième, dans cet ordre, avec le même geste : tourner pour
changer, appui bref pour passer au suivant.

| Réglage | Ligne 1 (exemple) | Ligne 2 | Plage |
|---|---|---|---|
| Jour | `Date: 23/12/2026` | `Regler le jour  ` | 1 à la longueur du mois |
| Mois | la même | `Regler le mois  ` | 1 à 12, en boucle |
| Année | la même | `Regler l'annee  ` | 2026 à 2099 |
| Heure | `Heure: 14:05    ` | `Regler l'heure  ` | 0 à 23, en boucle |
| Minute | la même | `Regler minutes  ` | 0 à 59, en boucle |

- Le champ en cours clignote, comme les autres réglages. Tout se fait en **heure
  locale**.
- **À l'entrée**, les cinq valeurs sont copiées de l'horloge ; si l'heure n'est pas
  fiable, elles partent du 1/1/2027 à 12 h 00. Un jour trop grand pour le mois est
  ramené au dernier du mois.
- **À la sortie du dernier**, l'horloge n'est écrite **que si une des cinq valeurs a
  été tournée** ; si l'heure n'était pas fiable, il faut que l'heure elle-même l'ait
  été. Secondes à zéro. Sinon, parcourir les réglages retarderait l'horloge, ou
  inventerait une heure en effaçant l'erreur.
- **Les dix premiers réglages s'enregistrent en quittant le dixième**, comme
  aujourd'hui ; on continue ensuite vers la date.
- Après 30 s sans action, on sort sans toucher à l'horloge. L'écran ne s'éteint pas si
  une erreur est là.
- La conversion peut changer de jour : le 01/07 à 00:30 s'écrit le 30/06 à 23:30.
  L'heure répétée d'octobre, de 2 h à 3 h, se lit comme l'heure d'hiver ; l'heure
  inexistante de mars, comme si l'été n'avait pas commencé.
- **Sans module d'horloge** (`rtc.begin()` en échec), ces cinq réglages n'existent
  pas : le dixième est le dernier, et l'appui de 1,5 s décrit plus bas ne fait rien.

**Après l'écriture** :

1. `coupureCourant` revient à faux (`rtc.adjust()` efface le témoin dans l'horloge), et
   la vérification d'horloge figée repart de zéro ;
2. une erreur d'horloge s'efface, et l'automatique reprend ; une erreur de fin de
   course reste ;
3. une ouverture due (brief 0005) est oubliée ;
4. sans erreur ni mouvement, hors des heures de nuit, une porte crue fermée s'ouvre.
   La nuit, la règle des 10 min du brief 0005 s'applique.

L'heure qui vient d'être réglée est fiable, y compris après `ERREUR_RTC_FIGE`. Ne pas
passer par `reprendreApresErreur()`, qui dirait le contraire.

**Pendant une erreur d'horloge**, on doit pouvoir atteindre ces réglages : l'acquitter
ne sert à rien, elle revient aussitôt. L'appui de 1,5 s, relâché avant 5 s, ouvre
alors directement le réglage du jour. C'est le **relâchement** qui l'ouvre, pour que
l'appui de 5 s acquitte sans passer par là. L'écran montre ces cinq réglages malgré
l'erreur. Pendant toute autre erreur ou une alerte, l'appui de 1,5 s ne fait toujours
rien. Si l'écran était éteint **au début de l'appui**, celui-ci ne fait que le
rallumer, relâchement compris.

**Le simulateur** gagne la rotation de l'encodeur, une horloge avec date complète, et
`adjust()`.

## Critères d'acceptation

Conditions de départ : celles de `code/essais/`. « Horloge » désigne ce que garde le
module ; « heure locale », ce que montre l'écran.

| # | Critère | Avant |
|---|---|---|
| H0 | Porte ouverte, basse collée à 18 h, erreur ; acquitter : l'erreur revient. Basse libérée à 20 h : aucun code 35 s après, et porte fermée à 23 h 15 | échoue |
| H1 | De 2025 à 2099, la bascule est juste : dernier dimanche de mars et d'octobre, 1 h 59 et 2 h en heure d'hiver, comparés à une table calculée hors du programme, versionnée avec les essais | — |
| H2 | Le 1er juillet, horloge à 6 h 41 : porte fermée ; à 6 h 42, avec une ouverture à 7 h 42, elle s'ouvre. Le 1er décembre, elle s'ouvre à 7 h 42 à l'horloge | échoue en juillet |
| H3 | Nuit du 28 mars 2027 : l'écran passe de 01:59 à 03:00. Nuit du 31 octobre 2027 : de 02:59 à 02:00. La porte, fermée, ne bouge pas, et s'ouvre une seule fois le matin | échoue |
| H4 | Démarrage le 1er juillet, horloge à 22 h 30, heure maximum à 23 h : porte fermée, car il est 23 h 30 | échoue |
| H5 | Parcourir les quinze réglages sans tourner : l'horloge n'est pas écrite, les dix réglages sont enregistrés | — |
| H6 | Régler 15/07/2027 14:05 : horloge au 15/07/2027 à 13:05:00, écran à 14:05. 01/07/2027 00:30 : horloge au 30/06/2027 à 23:30. 28/03/2027 02:30 : horloge au 28/03/2027, aucune erreur | — |
| H7 | 31 puis mois de février 2028 : 29/02/2028 ; 2027 : 28/02/2027 | — |
| H8 | Régler quatre valeurs, puis attendre 31 s : horloge intacte | — |
| H9 | Deux cas : heure perdue et année 2000 à midi ; horloge figée, puis réparée. Pour le premier : porte fermée, erreur. Écran allumé, appui de 2 s : `Date: 01/01/2027`. Pour les deux : régler la date et 14:00, sortir : aucun code, LED éteinte, porte ouverte 30 s après, `lostPower()` faux | échoue |
| H10 | Même erreur, appui de 5,5 s : acquittement, et jamais les réglages. Écran éteint, appui de 2 s : écran allumé, pas de réglages | — |
| H11 | Erreur de fin de course ou alerte, appui de 2 s : pas de réglages | passe |
| H12 | Année 2031 : aucune erreur. Année 2100 ou 2000 : `ERREUR_RTC_ABERRANT` | échoue pour 2031 |
| H13 | Chaque ligne des cinq réglages fait 16 caractères, champ clignotant ou non, sans débordement | — |
| H14 | Heure non fiable, traverser les cinq réglages sans tourner : horloge non écrite, l'erreur ou le témoin reste, la porte ne bouge pas | — |
| H15 | Sans erreur. Porte fermée, passer de 7:40 à 7:45, ouverture à 7:42 : elle s'ouvre. Ouverte à 7:42, passer à 23:30 : fermée 11 min après, et ne se rouvre pas dans l'heure. Heure perdue mais année valide, démarrage à midi, régler 12:00 : elle s'ouvre | — |
| H16 | Sans module d'horloge : après le dixième réglage, on sort ; appui de 2 s sans effet | — |
| H17 | Tous les essais des briefs précédents passent, au seul changement de date près | — |
| H18 | Le retour montre la sortie avant et après, pour les critères qui ont un « avant » | — |
| H19 | `pio run -d code` et `test_rtc` compilent sans avertissement ; place prise, sur 30 720 et 2 048 octets | — |
| H20 | Écran de démarrage `Poulailler v1.5` ; `1.4.0` ne reste que dans l'historique des versions en commentaire | — |

### Au banc, par l'auteur

⚠️ **Le boîtier contient du 220 V.** Tout ce qui demande d'y mettre la main, câble USB
et connecteurs compris, se fait **secteur débranché**. Le téléversement est fait par
Claude Code, à la demande de l'auteur, carte en USB. Pour les essais, faire passer
l'axe ou un repère du moteur hors du boîtier, ou regarder couvercle ouvert **sans y
mettre la main** : le sens du moteur ne se lit pas à l'écran.

Moteur détaché du tambour, fins de course libres, actionnées du doigt. L'heure se
règle au bouton : les essais de nuit se font en plein jour. Relever les dix réglages
**avant** de téléverser. Les deux délais maximaux restent à 15 s, valeur du banc : la
corde étant détachée, elle ne risque rien.

**À chaque mise sous tension**, le programme attend les fins de course, sans quoi il
finit en `ERR: CAPTEUR`. Quand le moteur descend, **tenir la basse plus de 1 s**, la
relâcher ; quand il monte, tenir la haute jusqu'à l'arrêt, la relâcher.

| # | Geste | Attendu |
|---|---|---|
| B1 | Relire les dix réglages | identiques, hors les deux délais |
| B2 | Régler la date et l'heure, couper et remettre le courant 1 min après | l'heure est juste |
| B3 | Mettre sous tension en tenant la basse ; la relâcher dès que le moteur monte, puis faire les gestes habituels | monte, descend, monte, s'arrête, sans code |
| B4 | Porte ouverte, basse tenue 35 s, puis relâchée 35 s | `ERR: CAPTEUR`, LED rapide, puis tout s'efface seul |
| B5 | Porte ouverte depuis plus de 10 min, régler l'heure une demi-heure après l'heure maximum | le moteur descend ; basse tenue plus de 1 s : `Porte fermee` |
| B6 | Rouvrir par appui bref, attendre 10 min, ne toucher à rien pendant la descente | `ERR OBSTACLE` au délai ; 10 min après, le moteur **monte d'abord** ; tenir la haute : il descend |
| B7 | Secteur débranché, retirer le connecteur 1 ; remettre sous tension, régler 12 h 59, attendre 13 h 02, allumer l'écran | `ALERTE LUMIERE` et l'état de la porte. ⚠️ Si l'alerte ne vient pas, l'entrée débranchée ne lit pas 0 : noter `Lum:`, l'essai ne prouve rien |
| B8 | Secteur débranché, remettre le connecteur ; puis remettre la date, l'heure et les dix réglages relevés | — |

**Si un essai échoue**, ne pas reposer l'appareil. Pour le reposer malgré tout,
téléverser le programme `e86b3dd`, celui d'avant ces deux briefs.

### Après la repose, par l'auteur

| # | Geste | Attendu |
|---|---|---|
| R1 | **Avant de rattacher la corde**, régler les deux délais maximaux à 6 s | 6 s aux deux. Au-delà de 6 s en fermeture, une porte bloquée peut remonter |
| R2 | Porte en bas, couper et remettre le courant | elle se soulève, redescend, puis s'ouvre ; aucun code |
| R3 | Un cycle par appuis brefs, puis regarder la porte ouverte en fin de journée | elle tient à quelques centimètres du haut |

## Point d'arrêt

Après H0 à H20, rendre le retour, avec B et R en attente.

## Relecture contradictoire

Dix points, dont deux bloquants, le 2026-12-23. Tous corrigés ; les critères ajoutés
n'ont pas été exécutés par Cowork.

| # | Point | Suite |
|---|---|---|
| 1 | Bloquant : les essais existants partent du 15 juin | corrigé : 15 janvier |
| 2 | Bloquant : au banc, chaque démarrage finissait en erreur | corrigé : gestes de mise sous tension |
| 3 | Traverser les réglages pouvait inventer une heure | corrigé : H14 |
| 4 | Porte non rouverte après une horloge figée | corrigé : H9 |
| 5 | Ouverture due et porte après un réglage | corrigé : une règle, H15 |
| 6 | Sans module d'horloge | corrigé : H16 |
| 7 | Écran éteint au début de l'appui | corrigé : H10 |
| 8 | Passage de minuit, heure inexistante | corrigé : H6 |
| 9 | Sécurité et observation au banc | corrigé |
| 10 | Marges, journal des versions, téléversement | corrigé |

## Clôture

- [x] Retour commité ; essais B au bilan, essais R reportés au brief 0007
- [x] Modes d'emploi à jour (Cowork) : réglages, heure d'été, délais maximaux ; et
  journal des versions, 1.5.0
- [x] Reprise et glossaire à jour (« heure locale », « heure d'hiver »)
- [x] Rien à la barrière sur le dernier commit

## Bilan

Terminé le 2026-12-25, au vu du [retour](../../retours/0006-retour-horloge.md) : H0 à H20
satisfaits. Programme téléversé le 2026-12-23. Au banc, d'après
l'auteur : B1, B2, B4, B5 et B7 réussis ; B3 conforme, mais l'écran affiche
`Fermeture...` dans les deux sens, ce qui a rendu la consigne confuse ; B6 observé en
partie, pour la même raison ; B8 non rapporté. Les essais ont révélé la panne du
moteur : ce qui reste, B6 et R1 à R3, passe au
[brief 0007](0007-moteur-qui-force.md).

Contrôle de Cowork : 217 séries de quatre jours, pannes et appuis tirés au hasard, sans
défaut, sauf l'heure répétée d'octobre, signalée dans le mode d'emploi.
