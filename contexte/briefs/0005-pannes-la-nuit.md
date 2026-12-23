# Brief 0005 — Les pannes qui laissent la porte ouverte

> **Exécutant** : Claude Code ; essais au banc par l'auteur
> **Décidé par** : [DECISIONS](../DECISIONS.md), entrées sur le capteur collé et sur
> les pannes de la nuit
> **Date** : 2026-12-23

## Pourquoi ce lot

L'appareil est déposé ; il ne se repose qu'une fois ce brief et le 0006 (l'horloge)
exécutés. Celui-ci ferme les pannes connues qui laissent la porte ouverte la nuit.

La plus grave n'était pas connue : la porte ouverte redescend un peu et libère la
fin de course haute (Q16). Si la basse colle, il n'y a donc jamais deux contacts
actifs : le soir, le programme voit la basse active, croit la porte fermée, et
n'affiche rien. Reproduit par Cowork avec le programme actuel.

La seconde tient à la corde : une fermeture bloquée continue de la dérouler. Les
essais suivants, qui partent de là, finissent par l'enrouler à l'envers, et la porte
**remonte** pendant qu'on croit la fermer. Constaté dans un simulateur avec corde et
tambour, aux mesures de l'auteur ; ⚠️ non observé sur la porte.

Une correction d'essai, faite hors du dépôt et non fournie, satisfait P1 à P26.

## Périmètre

Un commit par partie, avec ses essais :

1. **La position contredite.**
2. **L'horloge en panne** (Q10).
3. **L'obstacle de la nuit** (Q11).
4. **`test_complete`** (Q9) — supprimer
   `docs/testing/test_codes/test_complete/`.

Parties 1 à 3 : `code/poulailler_automatique/` et `code/essais/`.

## Exclusions

- **Pas d'autre document que le retour** — [METHODE](../METHODE.md) §3. Les renvois à
  `test_complete` seront retirés par Cowork.
- **Ne pas fermer la porte sur une erreur de fin de course** : sans savoir où elle
  est, la faire bouger seule est risqué. La LED prévient.
- **Ne pas toucher au réglage de l'horloge ni aux années admises** : brief 0006.
- **Ni réglage nouveau, ni adresse EEPROM déplacée.**
- **Ne pas téléverser** avant le brief 0006, sauf demande de l'auteur.

## Spécification

« Collée » : la fin de course reste active alors que la porte n'y est pas.
« Muette » : elle ne s'active jamais.

### Partie 1 — La position contredite

**Ce que veut dire `porteOuverte`** : vrai dès que la porte n'est plus certainement
fermée. Il passe à vrai quand une ouverture **commence**, et au début de la
calibration ; il ne passe à faux que lorsque la basse est atteinte. Une ouverture
bloquée laisse donc une porte à fermer le soir.

**À l'arrêt** (`ARRET`), sans erreur ou pendant une erreur d'horloge : porte crue ouverte et basse active, ou crue
fermée et haute active, pendant 30 s sans interruption : lever une erreur. Vaut dans
les réglages et pendant une alerte. Ne vaut ni en mouvement, ni après un obstacle, ni
tant que de la corde est à reprendre (partie 3).

**Cette erreur se lève seule** quand la contradiction a cessé pendant 30 s : une
poule posée sur la fin de course ne doit pas laisser la porte ouverte la nuit
(commit `aa0a159`). Il en va de même de celle que lève `verifierCoherenceCapteurs()`
avant un mouvement. Les autres erreurs attendent toujours l'acquittement.

**Avant une fermeture** depuis `ARRET`, sans corde à reprendre : si la basse est déjà
active, ne pas bouger ; la règle des 30 s fera le reste.
`verifierCoherenceCapteurs()` garde son rôle avant tout mouvement.

**Le code** : `ERREUR_CAPTEURS_INCOHERENTS` si les deux sont actives, sinon
`ERREUR_CAPTEUR_FIN_COURSE_HS`. L'écran s'allume.

**Une erreur de fin de course passe avant une erreur d'horloge**, qui ne la remplace
plus : sinon la partie 2 ferait bouger une porte dont on ignore la position.

**Vérifier la basse** : monter jusqu'à ce qu'elle se libère, que la haute s'active, ou
que le délai maximal d'ouverture passe. Libérée, elle disait vrai. Encore active, elle
est collée : redescendre **autant de temps qu'on est monté, au plus le délai maximal
de fermeture**, pour laisser la porte où elle était, puis lever l'erreur. Cela se fait au début de
`calibrerPorteDemarrage()` si la basse seule est active ; libérée, attendre 500 ms et
suivre la calibration actuelle.

**Quand la basse s'active pendant une fermeture**, arrêter le moteur et la relire 1 s
après. Toujours active : la porte est fermée. Libérée : reprendre la descente, avec le
même délai maximal ; c'était une poule.

**L'appui bref pendant une erreur de fin de course**, si la basse est active, ouvre la
porte au lieu de la fermer : l'auteur doit pouvoir libérer les poules sur place.

**Après l'acquittement d'une erreur**, la basse seule active ne suffit plus à croire
la porte fermée : relancer la calibration. En journée, une porte en bas se rouvre
donc.

### Partie 2 — L'horloge en panne

Pendant `ERREUR_RTC_ABERRANT` et `ERREUR_RTC_FIGE`, en mode normal, une porte crue
ouverte se ferme quand la lumière reste sous le seuil pendant toute la temporisation,
**sans regarder l'heure**, y compris après un obstacle. Elle ne se rouvre pas seule.
Tout le reste de l'automatique est suspendu, comme aujourd'hui ; l'écran et la LED ne
changent pas.

**Horloge absente au démarrage** : `setup()` s'arrête aujourd'hui dans une boucle
sans fin. Continuer à la place, et retenir que `rtc.begin()` a échoué : jusqu'au
redémarrage, l'heure n'est pas fiable et `ERREUR_RTC_ABERRANT` se lève, **quelle que
soit l'année lue**, qui peut être n'importe laquelle.

Reste une limite, acceptée : une horloge encore figée, acquittée, peut commander la
porte pendant 2 à 4 min, avant que l'erreur ne revienne.

### Partie 3 — L'obstacle et la nuit

**La corde à reprendre.** Une fermeture qui dépasse son délai laisse de la corde
déroulée en trop, au plus la durée de ce mouvement : la retenir. La fermeture
suivante, quelle qu'en soit l'origine, commence alors par une **remontée**, attend
500 ms, puis descend. La remontée finit au premier de ces événements :

- la haute s'active. Si elle était déjà active au départ, elle ne compte qu'après
  s'être libérée : la corde est peut-être à l'envers, et la porte doit d'abord
  redescendre ;
- la basse était active au départ, et se libère : la porte était tombée en bas, la
  corde est tendue ;
- la durée retenue **plus le délai maximal d'ouverture** est passée, car le moteur
  monte moins vite qu'il ne descend. Si la haute est restée active depuis le départ,
  une fois et demie la durée retenue suffit.

La durée retenue revient ensuite à zéro. Si la basse est encore active à la fin, elle
est collée : redescendre et lever l'erreur, comme à la partie 1. Une basse
active après un obstacle se vérifie ainsi même sans corde à reprendre.

- La remontée est un état de plus dans `EtatPorte`, surveillé à chaque passage comme
  les deux autres mouvements, y compris dans `reprendreApresErreur()` ; l'écran y
  montre `Fermeture...`.
- Une ouverture qui suit une fermeture bloquée ajoute la durée retenue à son délai
  maximal.
- La calibration retient et reprend la corde de même.

**La corde à l'envers.** Pendant une fermeture, si la haute s'active alors qu'elle
s'était libérée depuis plus d'une seconde, la porte remonte : arrêter aussitôt, comme
pour un obstacle. Une haute restée active depuis le départ ne compte pas : elle est
collée, et la porte doit se fermer quand même.

**L'appui bref après un obstacle** réessaie dans le sens du dernier mouvement, sans
repasser par `ARRET`.

**La nuit.** Pendant les heures de nuit, en mode normal et sans erreur, une porte crue
ouverte, à l'arrêt ou après un obstacle, se ferme dès que **10 min** se sont écoulées
depuis la fin du dernier mouvement, quelle que soit la lumière. Cette règle remplace la
fermeture à la minute de l'heure maximum, et la temporisation à la lumière ne
s'applique plus pendant ces heures : une temporisation en cours est effacée. Une
porte ouverte à la main la nuit se referme donc après 10 min.

**Le matin**, l'ouverture devient **due** quand l'horloge atteint l'heure
d'ouverture, quel que soit le mode, et le reste une heure au plus. Elle se fait dès
que l'automatique est actif et qu'aucun mouvement n'est en cours, si la porte est
fermée ou en état d'obstacle ; elle n'est tentée qu'une fois. Un essai de fermeture à
cheval sur cette minute ne la fait donc plus manquer.

## Critères d'acceptation

Conditions de départ : celles de `code/essais/`. Pour P1 à P26, la porte du simulateur
est celle de l'auteur, mesurée par lui, et les deux délais maximaux valent **6 s**,
son réglage. Le simulateur gagne pour cela :

- une porte qui **redescend de 5 %** de sa course en quelques secondes une fois en
  haut ;
- des fins de course collées ou muettes, une horloge absente, une horloge figée ;
- une course réglable : 50 cm, **3 s en descente et 4 s en montée** ;
- une **corde sur un tambour** : 80 cm, soit 4,8 s de déroulement ; au-delà, elle
  s'enroule à l'envers, et la porte remonte une fois les 30 cm de réserve repris. Une
  porte bloquée ne descend pas sous l'obstacle.

Les 52 cas existants gardent leur porte de 8 s, sans corde.

Un cas au moins par critère, chacun limité à 10 s de calcul, sans quoi P11 bloque
tout avant correction. « Lumière basse » : 5, et non 0, qui lèverait l'alerte de 13 h.

| # | Critère | Avant |
|---|---|---|
| P1 | Porte ouverte, basse collée à 14 h : aucun code 28 s après, `ERREUR_CAPTEUR_FIN_COURSE_HS` 33 s après, moteur jamais lancé | échoue |
| P2 | Lumière basse, basse collée quelques secondes avant la fermeture : erreur dans la minute, `porteOuverte` vrai, moteur jamais lancé | échoue : crue fermée |
| P3 | Démarrage à 2 h, basse collée, porte à 95 % puis porte en bas : une erreur de fin de course, moteur arrêté ; dans le second cas, **porte en bas à la fin** | échoue |
| P4 | Démarrage porte en bas, tout sain : à 2 h, fermée ; à 12 h, ouverte ; aucun code | passe |
| P5 | Basse collée, erreur, acquitter : l'erreur revient en moins de 40 s, moteur arrêté. Décollée avant l'acquittement : aucun code, porte ouverte | échoue |
| P6 | Basse active 60 s, porte ouverte : erreur. Libérée : aucun code 35 s après, sans appui ; lumière basse le soir : fermée à 16 h 12 | échoue |
| P7 | Porte fermée, haute collée : `ERREUR_CAPTEURS_INCOHERENTS` en moins de 40 s | échoue |
| P8 | Fermeture bloquée, puis la porte tombe en bas : aucun code 60 s après ; appui bref, écran allumé : fermée, aucun code. De même, mais basse collée et porte toujours bloquée : erreur, `porteOuverte` vrai. La nuit, porte tombée après un obstacle : la vérification ne l'ouvre pas de plus de 20 % ; si la basse est aussi collée, erreur et porte en bas à la fin | échoue, sauf le premier cas |
| P9 | Année 2000 à midi : ouverte à 18 h. Lumière basse : encore ouverte 5 min après, fermée 12 min après. Lumière revenue : encore fermée 12 h après. L'erreur est là tout du long | échoue |
| P10 | Horloge figée à midi jusqu'à l'erreur, puis lumière basse : fermée 12 min après | échoue |
| P11 | Horloge absente au démarrage à midi, **année lue valide** : `setup()` se termine, porte fermée, `ERREUR_RTC_ABERRANT`. Appui bref, écran allumé : ouverte. Lumière basse : fermée 12 min après | échoue : ne finit pas |
| P12 | Porte bloquée à 60 % à partir de 22 h 58 : 9 à 13 essais en deux heures, au moins 590 s entre la fin de l'un et le début du suivant, et **jamais de montée pendant une descente du moteur**. Débloquée : fermée en moins de 12 min. Deux cas : lumière à 800, et basse | échoue |
| P13 | La même porte, bloquée jusqu'à 6 h 59 : ouverte à 7 h 03, aucun code | échoue |
| P14 | Alerte de tension, puis basse collée : l'erreur remplace l'alerte | échoue |
| P15 | Ouverture bloquée à 7 h, débloquée à 7 h 05, lumière basse à 16 h : fermée à 16 h 30 | échoue |
| P16 | Haute muette : ouverture par appui bref, `ERREUR_OBSTACLE` ; lumière basse à 16 h : fermée à 16 h 30 | échoue |
| P17 | Basse collée, erreur, puis année 2000 : le code ne change pas, et le moteur ne se lance pas à la nuit. Dans l'ordre inverse, l'erreur de fin de course prend la place, même résultat | échoue |
| P18 | Obstacle la nuit, appui de 1,5 s, puis débloquée : fermée en moins de 12 min, aucun code | échoue |
| P19 | Ouverte à la main à 1 h : encore ouverte 9 min après, fermée 11 min après | échoue |
| P20 | Porte bloquée à 60 % de 16 h à 22 h, lumière basse : jamais de montée pendant une descente du moteur | échoue |
| P21 | Délai maximal de fermeture à 30 s, porte bloquée à 60 % de 22 h 58 à 3 h, puis débloquée : fermée 13 min après | échoue |
| P22 | Un essai de nuit lancé 5 s, 20 s, 40 s ou 58 s avant l'heure d'ouverture, porte débloquée ensuite : ouverte 4 min après l'heure, aucun code | ne montre rien : aucun essai |
| P23 | Basse active 0,3 s pendant la descente : la porte finit de se fermer, aucun code | échoue |
| P24 | Démarrage à midi, porte en bas, basse collée ; appui bref, écran allumé : porte ouverte, moteur arrêté | échoue |
| P25 | Haute collée, porte ouverte, lumière basse : fermée le soir | passe |
| P26 | Lumière basse à 22 h 55 : porte fermée et écran éteint à 23 h 31 | passe |
| P27 | Les 52 cas existants passent. Trois seulement changent : **A2**, après l'acquittement, porte ouverte 25 s plus tard, sans code ni réglages ; **A6**, le moteur tourne 75 s, remontée comprise ; **A11**, l'erreur de fin de course garde la place, et la suite est inchangée | — |
| P28 | Le retour montre la sortie de P1 à P26 avant la correction, puis après | — |
| P29 | `pio run -d code` et `test_rtc` compilent sans avertissement ; place prise avant et après | — |
| P30 | `test_complete` n'est plus dans l'arbre | — |

Les essais au banc sont dans le brief 0006, pour ne téléverser qu'une fois.

## Point d'arrêt

Après P1 à P30, rendre le retour et s'arrêter.

## Relecture contradictoire

Première passe le 2026-12-23 : treize points, dont quatre bloquants. La conception a
été revue, et les critères exécutés de nouveau par Cowork, avec une corde.

| # | Point | Suite |
|---|---|---|
| 1 | Bloquant : vérifier la basse pouvait ouvrir une porte fermée | corrigé : la porte revient où elle était ; P3 |
| 2 | Bloquant : ouverture bloquée, jamais refermée | corrigé : sens de `porteOuverte` ; P15, P16 |
| 3 | Bloquant : l'horloge effaçait une erreur de fin de course | corrigé : priorité ; P17 |
| 4 | Bloquant : une poule sur la basse laissait la porte ouverte la nuit | corrigé : l'erreur se lève seule ; P6 |
| 5 | La corde et les essais répétés | corrigé : corde reprise ; P12, P20. Le temps de course réel reste à mesurer |
| 6 | L'appui de 1,5 s annulait les essais | corrigé : règle de la nuit ; P18 |
| 7 | Basse collée crue après un obstacle | corrigé : P8 |
| 8 | Lumière et essais de nuit concurrents | corrigé : une seule règle ; P12 |
| 9, 10 | Deux fins de course actives, choix du code | précisé |
| 11 | P11 bloquait la suite des essais | corrigé : temps limité |
| 12 | Année lue sans horloge | corrigé : P11 lit une année valide |
| 13 | Vocabulaire, ouverture répétée, horloge figée | corrigé ; limite écrite |

Seconde passe, sur la conception revue : neuf points, dont trois bloquants. Tous
reproduits par Cowork, puis corrigés.

| # | Point | Suite |
|---|---|---|
| 1 | Bloquant : avec un délai de 30 s, la corde à l'envers bloquait toute la nuit | corrigé : corde à l'envers ; P21 |
| 2 | Bloquant : le moteur monte moins vite qu'il ne descend | corrigé : remontée jusqu'à la haute ; simulateur plus lent en montée |
| 3 | Bloquant : un essai à cheval faisait manquer l'ouverture | corrigé : ouverture due ; P22 |
| 4 | Horloge en panne, puis basse collée | corrigé : P17 |
| 5 | La vérification rouvrait une porte tombée | corrigé : P8 |
| 6 | Une poule touche la basse pendant la descente | corrigé : P23 |
| 7 | Basse collée : impossible d'ouvrir au bouton | corrigé : P24 |
| 8 | Porte ouverte à la main la nuit, refermée après 10 min | accepté par l'auteur le 2026-12-23 |
| 9 | Temporisation à cheval, acquittement en remontée, doublon | corrigé : P26, partie 3 |

## Clôture

- [x] Retour commité, intégration continue vérifiée
- [x] Documentation à jour (Cowork) : utilisation, essais, dépannage, renvois à
  `test_complete`, journal des versions
- [x] Point de reprise mis à jour
- [x] Barrière muette sur le dernier commit

## Bilan

Terminé le 2026-12-23, au vu du
[retour](../../retours/0005-retour-pannes-la-nuit.md) : P1 à P30 satisfaits dans le
simulateur. Rien n'est téléversé ; les essais au banc restent au brief 0006.

Contrôle de Cowork sur `984e76d` : ses 34 cas passent, aux mesures de la porte. Puis
environ 640 séries de trois jours, pannes et appuis tirés au hasard : aucune nuit
porte ouverte sans signe, aucun moteur emballé, aucune porte crue fermée à tort. Reste
trouvé : acquittée pendant que la basse est encore collée, l'erreur ne se lève plus
seule. Corrigé au brief 0006, partie 0.

Les deux choix d'implémentation signalés par l'exécutant sont acceptés.
