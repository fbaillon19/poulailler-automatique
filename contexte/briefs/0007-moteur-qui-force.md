# Brief 0007 — Le moteur qui force s'arrête

> **Exécutant** : Claude Code, branche `brief-0007`, depuis le dernier commit de
> `brief-0006` ; puis l'auteur, au banc
> **Décidé par** : [DECISIONS](../DECISIONS.md), entrées du 2026-12-24
> **Date** : 2026-12-24

## Pourquoi ce lot

Le moteur a grillé, et rien ne l'avait annoncé. Un moteur bloqué restait sous tension
jusqu'au délai maximal. Le nouveau est suivi par un capteur de courant, l'INA226, dont
le câblage est dans [wiring_guide](../../docs/wiring_guide.md).

Cowork a essayé cette spécification dans un prototype jetable, corrections
de la relecture comprises : dix-sept cas nouveaux passent, et les 120 cas existants aussi,
aux quatre exceptions de M13 près.
Compilé avec le cœur Arduino 1.8.6 et non PlatformIO, le prototype prend environ
1 700 octets de plus. ⚠️ Rien n'a tourné sur un vrai capteur.

## Périmètre

0. **Le bus I2C ne bloque plus le programme** — un commit.
1. **Le capteur de courant et l'arrêt du moteur** — un commit.
2. **L'écran** — un commit.
3. **La version 1.6.0** — un commit, aux mêmes endroits que la 1.5.0.

Rien hors de `code/poulailler_automatique/` et `code/essais/`.

## Exclusions

- **Dans la documentation, le retour seul** — [METHODE](../METHODE.md) §3.
- **Pas de nouvelle bibliothèque** : trois registres se lisent avec `Wire`, et les
  versions sont figées.
- **Pas de nouveau réglage**, ni de changement aux quinze existants ou à l'EEPROM. Le
  seuil de courant est une constante, juste sous la saturation du capteur.
- **Pas d'historique** : le dernier relevé seul, en mémoire vive —
  [INTENTION](../INTENTION.md).
- **Aucun arrêt sur un courant trop faible** : le délai maximal s'en charge.
- **Ne pas toucher à `verifierTension()`**, sauf la priorité des alertes : elle
  surveille le 5 V ; la partie 1 ajoute le 12 V.

## Spécification

### Partie 0 — Le bus

Le capteur ajoute des fils sur le bus, près du moteur. Aujourd'hui, un bus coincé
arrête le programme pour toujours, **moteur en marche s'il tournait**.

- **Avant** `lcd.init()`, donc avant tout échange : `Wire.setWireTimeout(3000, true)`.
  Un bus coincé dès la mise sous tension ne doit pas empêcher la porte de se fermer.
- **Toutes les lectures de l'heure** passent par une fonction. Elle efface le témoin
  de dépassement, interroge l'adresse 0x68, lit `rtc.now()` si elle répond, et ne garde
  la valeur que si le témoin est resté bas. Sinon, elle rend la dernière heure lue, ou
  le 1er janvier 2000 si aucune ne l'a été. Une panne brève ne se voit donc pas, sauf
  si aucune heure n'a encore été lue ; une panne qui dure devient une horloge figée,
  déjà traitée.
- **Tant que le dernier échange, avec l'horloge ou le capteur, a dépassé le délai et que
  le moteur tourne, l'écran n'est pas rafraîchi**, calibration comprise :
  ses 32 caractères coûteraient plus d'une demi-seconde.

### Partie 1 — Le capteur

INA226 à l'adresse 0x40, résistance de mesure de 0,1 Ω, dans le 12 V du module moteur
seul.

| Registre | Usage |
|---|---|
| 0x00 | configuration : écrire `0x4527` (moyenne de 16 mesures), relire |
| 0x01 | courant, signé : mA = valeur absolue / 40, saturé à 819 |
| 0x02 | tension du 12 V : mV = valeur × 5 / 4 |

Octet de poids fort en premier. Le registre de calibration ne sert pas. ⚠️ Un `int` du
Nano a 16 bits : 12,1 V × 5 y déborde, et la valeur absolue de `0x8000` reste négative.
Calculer en `int32_t`. Le simulateur ne verrait pas l'erreur.

**À chaque mise en marche du moteur**, le capteur est configuré puis relu. S'il ne
rend pas `0x4527`, il est absent pour ce mouvement, qui se fait quand même, sous la
seule garde des fins de course et du délai maximal.

**Pendant la marche**, une mesure toutes les 40 ms au plus, à partir de 500 ms après la
mise en marche, à cause du courant de démarrage. Une mesure ratée est ignorée, et remet
à zéro le compte ci-dessous.

**Le moteur force** quand le courant reste à 800 mA ou plus pendant 300 ms. La fin de
course du sens de marche et le délai maximal passent avant. Dans
`gererMouvementPorte()`, le moteur s'arrête alors :

| Mouvement | Suite |
|---|---|
| ouverture | comme à un délai dépassé : `ERREUR_OBSTACLE` |
| fermeture | de même, avec la corde à reprendre |
| remontée | comme à sa limite de temps : arrêt, puis descente |

**Le courant n'arrête pas le moteur** dans deux cas, où seuls valent les fins de course
et le délai maximal, pour qu'un capteur qui ment ne laisse pas les poules dehors :

- **pendant la calibration**, au démarrage ou après un acquittement ;
- **après deux ouvertures ou fermetures de suite arrêtées parce que le moteur force** :
  la suivante ignore le courant, remontée comprise. Le compte repart de zéro à une fin
  de course atteinte ou à un délai dépassé. L'arrêt d'une remontée ne compte pas.

**Le relevé** : le courant le plus fort et la tension la plus basse mesurés pendant la
dernière marche, dans un seul sens. Il est publié à chaque arrêt, une seule fois. Une
marche sans aucune mesure, ou un arrêt sans marche, garde le relevé précédent.
Trois endroits à ne pas oublier : la coupure directe des broches quand la basse
s'active, la remise en marche par `relireBas()`, et l'`arreterMoteur()` de `setup()`,
avant tout échange. `verifierBasse()` et `redescendreEtSignaler()`, qui ont leur propre
boucle, ne mesurent rien.

**Deux alertes**, qui ne suspendent rien :

- `ALERTE_TENSION_FAIBLE`, existante, aussi quand la tension du relevé est sous
  10 500 mV, à la publication seulement : acquittée, elle ne revient qu'au mouvement
  suivant. Un bon relevé ne l'efface pas. Un fil de mesure débranché lit 0 et la lève ;
- `ALERTE_CAPTEUR_COURANT = 12`, nouvelle, quand le capteur est absent à une mise en
  marche. Elle se lève seule à la mise en marche suivante s'il répond.

Priorité : erreur, puis lumière, puis tension, puis courant.

### Partie 2 — L'écran

| Quand | Ligne | Texte |
|---|---|---|
| tour à tour avec l'heure et la lumière, 3 s chacune | 1 | `Mot: 320mA 12.1V` |
| courant du relevé à 800 mA ou plus | 1 | `Mot:>819mA 12.1V` |
| aucun relevé, ou capteur absent et alerte acquittée | 1 | `Mot: ?          ` |
| capteur absent | 1 | `ALERTE COURANT  ` |
| remontée | 2 | `Remontee...     ` |
| vérification de la basse | 2 | `Verif. capteur  ` |
| redescente avant une erreur | 2 | `Descente...     ` |
| moteur arrêté parce qu'il force | 2 | `ERR MOTEUR FORCE` |

`Fermeture...` n'apparaît donc plus que moteur en descente, ou pendant la relecture de
la basse. La deuxième ligne suit le mouvement **pendant la calibration aussi**, qui
affiche aujourd'hui `Fermeture...` même quand le moteur monte. `ERR OBSTACLE` reste
pour un délai dépassé. Le relevé est aligné à droite : `  5mA`, ` 45mA`, ` 9.0V`.

### Le simulateur

`Wire` devient un vrai remplaçant : capteur présent ou absent, courant et tension
réglables, courant de blocage à part. Un bus coincé fait durer 3 ms chaque échange, **ceux
de l'écran et de l'horloge compris** ; les essais lisent alors l'heure sans passer par
lui. Au démarrage du moteur, le courant de blocage dure 150 ms. **Par défaut, une porte
bloquée ne fait pas forcer le moteur** : les essais existants supposent qu'il tourne
jusqu'au délai. Les vitesses de la porte de l'auteur deviennent réglables.

## Critères d'acceptation

Conditions de départ : celles de `code/essais/`, porte de l'auteur. « Forcer » : courant
de blocage à 2 500 mA quand la porte est bloquée ou en haut.

| # | Critère | Avant |
|---|---|---|
| M1 | Ouverture, haute muette : moteur arrêté au plus 1 s après l'arrivée en haut, `ERR MOTEUR FORCE`, porte crue ouverte | échoue |
| M2 | Porte bloquée à l'heure maximum, 23 h : moins de 1,5 s de moteur jusqu'à 23 h 05, moins de 80 s jusqu'à 1 h ; débloquée à 1 h, porte fermée à 1 h 15, aucun code | échoue |
| M3 | Courant de 2 500 mA pendant les 450 premières ms, 300 ensuite : cycle normal, relevé à 300 mA. Pointe de 200 ms à mi-course : pas d'arrêt. De 500 ms : arrêt | — |
| M4 | Capteur qui rend toujours `0x8000` : porte ouverte au démarrage, puis fermée au plus 30 min après l'heure maximum. Porte bloquée : le troisième essai va jusqu'au délai | — |
| M5 | Capteur absent dès le démarrage : `ALERTE COURANT`, porte ouverte, puis fermée la nuit. Capteur rebranché : aucun code après l'ouverture du matin | — |
| M6 | Capteur perdu 1,5 s après le début d'une fermeture : elle se termine, porte fermée | — |
| M7 | 9 V pendant la calibration : `ALERTE TENSION`, porte ouverte. Fil de mesure débranché : de même. 9 V moteur arrêté seulement : aucun code | échoue |
| M8 | Bus coincé pendant une fermeture : elle se termine, porte fermée ; bus libéré 3 s après : aucun code dans les 2 min. L'écran ne retarde pas l'arrêt : moins de 0,3 s contre la butée. Bus coincé dès la mise sous tension : `setup()` finit, porte en bas | échoue |
| M9 | La nuit, vingt pannes de bus de 1 s, une par minute : porte immobile, aucun code. Panne de 5 min : `ERREUR_RTC_FIGE` | — |
| M10 | Courant négatif, capteur monté à l'envers : mêmes résultats qu'en M1 | échoue |
| M11 | Chaque texte de la partie 2, au moment dit, calibration comprise ; 16 caractères, sans débordement, pour 5, 45, 320 et 819 mA, et pour 9,0 et 12,1 V | échoue |
| M12 | Alerte de courant, puis 5 V trop bas : `ALERTE TENSION`. L'inverse ne remplace rien. Une erreur reste une erreur. Alerte de tension du relevé acquittée : elle ne revient qu'après un mouvement | — |
| M13 | Les 120 cas existants passent. Seuls changements admis : S8 et S11 acceptent aussi `Mot:` en ligne 1, les deux cas de S10 `Remontee...` en ligne 2 | — |
| M14 | Les cas du brief 0005 passent aussi à 8,5 cm/s en montée et 9,5 en descente, délais à 8 s. P21, qui a son propre délai de 30 s, le garde | — |
| M15 | Les sorties avant et après, comme en H18 | — |
| M16 | Compilation et place prise, comme en H19 | — |
| M17 | Écran de démarrage `Poulailler v1.6` ; aucun `1.5.0` hors de l'historique en commentaire | — |

### Au banc, par l'auteur

L'ancienne alimentation est retirée : plus de 220 V dans le boîtier. Débrancher le 12 V
avant de toucher aux fils, et avant de brancher le câble USB. Téléversement et
gestes de démarrage, fins de course tenues du doigt : comme au
[brief 0006](0006-horloge.md), qui porte aussi H18 et H19.

⚠️ **Mains, cheveux et vêtements loin du tambour** : ce moteur est bien plus fort que
l'ancien.

| # | Geste | Attendu |
|---|---|---|
| D1 | Avant de brancher l'Arduino, régler le convertisseur | 5,0 V, et de même vis vernie |
| D2 | Moteur débranché, mettre sous tension, faire les gestes de démarrage. **Régler les deux délais maximaux à 8 s** et la date | `Mot:` à moins de 100 mA, et la tension du bloc à 0,3 V près ; aucune alerte |
| D3 | Brancher le moteur, sans corde : une ouverture | le tambour tourne dans le sens qui enroule ; sinon, inverser les deux fils du moteur |
| D4 | Retirer les seuls fils SDA et SCL du capteur, remettre sous tension ; puis les remettre | `ALERTE COURANT`, moteur en marche ; puis plus rien |
| D5 | Suspendre 1 kg à la corde, rien ni personne dessous ; le monter de 50 cm, haute tenue à l'arrivée, chronométrer ; de même en descente | courant du relevé **sous 500 mA**, tension au-dessus de 11,5 V, aucune alerte. Noter les quatre valeurs |
| D6 | Porte fermée, attacher la corde, un peu lâche, à un point fixe très solide. Lancer une ouverture, s'écarter, la main sur la prise du 12 V | moteur arrêté moins de 1 s après que la corde s'est tendue, `ERR MOTEUR FORCE`. **Sinon, débrancher aussitôt** |
| D7 | 12 V débranché, **retirer la corde** ; remettre sous tension, porte ouverte ; régler l'heure une demi-heure après l'heure maximum, et ne plus rien toucher | dans les 10 min, `Fermeture...`, puis `ERR OBSTACLE` à 8 s ; 10 min après, `Remontee...` ; tenir la haute : `Fermeture...` |
| D8 | Régler les deux délais maximaux au temps de D5 plus 2 s, arrondi au-dessus, sans dépasser 11 s ; remettre la date et l'heure | — |

**Si D6 échoue**, ne pas reposer : le moteur bloqué prend moins que le seuil, ou le
capteur est mal câblé.

**Si D5 donne 500 mA ou plus**, ne pas reposer : la marge serait trop faible, et un
moteur durci par le froid pourrait s'arrêter un soir. Il faudra une résistance de
mesure plus petite, et une autre constante.

### Après la repose, par l'auteur

| # | Geste | Attendu |
|---|---|---|
| R1 | Un cycle par appuis brefs, porte attachée | délais tenus ; noter le relevé d'une montée |
| R2, R3 | Ceux du brief 0006 | inchangé |

## Point d'arrêt

Après M1 à M17, rendre le retour, avec D et R en attente.

## Relecture contradictoire

Le 2026-12-24 : à corriger avant de partir. Quatre points bloquants, sept à préciser,
trois mineurs ; tous corrigés, et le prototype réessayé.

| # | Point | Suite |
|---|---|---|
| 1 | D6 puis D7 relançait la traction ; délais de 15 s trop longs | corrigé : 8 s dès D2, corde retirée en D7 |
| 2 | D3 demandait un moteur débranché | corrigé : ordre, et fils nommés |
| 3 | Bus coincé au démarrage | corrigé : délai posé avant l'écran, M8 |
| 4 | Débordements sur 16 bits | corrigé : `int32_t`, M4 |
| 5 | Un capteur qui ment laissait la porte ouverte | corrigé, dans le sens de la décision : deux cas où il est ignoré, M4 |
| 6 | D6 sans suite en cas d'échec | corrigé |
| 7 | Seuil de 50 mA trop bas en D2 | corrigé : 100 mA |
| 8 | Quand l'alerte de tension revient | corrigé : à la publication, M12 |
| 9 | Écran pendant la calibration, bus coincé | corrigé : dernier échange, quel qu'il soit |
| 10 | Le simulateur rendait M8 et M9 vides | corrigé : l'écran et l'horloge paient aussi |
| 11 | Chemins du moteur non nommés | corrigé |
| 12 | P21, deux textes pour un capteur absent, année 2000 | corrigé |

## Clôture

- [ ] Retour commité, avec les essais D et R
- [ ] Modes d'emploi à jour (Cowork) : écran, alertes, délais maximaux ; et journal des
  versions, 1.6.0
- [ ] Reprise et glossaire à jour
- [ ] Rien à la barrière sur le dernier commit

## Bilan

Provisoire, au 2026-12-25 : M1 à M17 satisfaits d'après le
[retour](../../retours/0007-retour-moteur-qui-force.md), D et R en attente.

Contrôle de Cowork sur `1f2bfdd` : les 191 cas passent ; ses propres cas aussi, avec son
propre simulateur du capteur ; puis 212 séries de quatre jours, bus, capteur, moteur et
appuis en panne au hasard : aucune nuit porte ouverte sans signe, aucun moteur emballé.
Les calculs sur 32 bits, que le simulateur ne vérifie pas, ont été relus : ils sont
justes. Les trois points trouvés en chemin par l'exécutant sont acceptés : ils ne
laissent pas la porte ouverte sans signe.
