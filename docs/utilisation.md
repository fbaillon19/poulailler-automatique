# Se servir de la porte

> Ce que fait la porte, comment la régler, ce que disent l'écran et la LED.
> Écrit d'après le code de la version 1.6.0 ([CHANGELOG](../CHANGELOG.md)). Les défauts connus sont dans
> [REPRISE](../contexte/REPRISE.md).

## Ce que la porte fait seule

- **Ouverture** à l'heure réglée.
- **Fermeture à la nuit** : quand la lumière reste sous le seuil pendant toute
  la temporisation, et jamais avant l'heure minimum de fermeture. Si la lumière
  revient, la temporisation est annulée.
- **La nuit**, dès l'heure maximum et jusqu'à l'ouverture du matin : une porte
  ouverte se ferme quelle que soit la lumière, 10 min après son dernier mouvement.
  Une porte ouverte à la main la nuit se referme donc seule.
- **Obstacle** : si la fin de course n'est pas atteinte dans le délai réglé, le moteur
  s'arrête et l'écran affiche `ERR OBSTACLE`. À la nuit, la porte réessaie de se
  fermer toutes les 10 min environ. Elle **remonte d'abord**, pour reprendre la corde
  déroulée en trop.
- **Moteur qui force** : il s'arrête en moins d'une seconde, avec `ERR MOTEUR FORCE`, et
  la suite est celle d'un obstacle. Après deux arrêts de suite, l'essai suivant ignore
  le courant et va jusqu'au délai, au cas où le capteur mentirait.
- **Une fin de course qui contredit la position** pendant 30 s, collée par le froid par
  exemple, lève une erreur. Si c'était une poule posée dessus, l'erreur s'efface
  seule 30 s après son départ.

## Au démarrage

⚠️ À chaque mise sous tension, la porte bouge : elle se ferme complètement, puis
s'ouvre complètement, pour vérifier les deux fins de course. Si elle est en bas, elle
se soulève d'abord un peu, pour vérifier que la fin de course basse n'est pas collée.
Elle **reste fermée** dans deux cas :

- entre l'heure maximum de fermeture et l'heure d'ouverture ; elle s'ouvre alors
  à l'heure d'ouverture ;
- si l'horloge a perdu l'heure, même en plein jour, et à chaque mise sous tension
  jusqu'à ce qu'elle soit remise à l'heure. La LED clignote alors toutes les
  0,5 s, ou l'écran affiche `Heure aberrante`. Un appui bref ouvre la porte.

## L'encodeur

| Geste | Écran allumé | Écran éteint |
|---|---|---|
| Appui bref | ouvre ou ferme la porte ; après un obstacle, réessaie dans le même sens ; pendant une erreur de fin de course, porte en bas, l'ouvre | rallume l'écran |
| Appui de 1,5 s | entre dans les réglages ; après un obstacle, efface l'erreur | rallume l'écran |
| Appui de 5 s | acquitte l'erreur ou l'alerte, et relance le mode automatique | de même |
| Rotation | change la valeur, dans un réglage seulement | — |

Tant qu'une erreur ou une alerte est affichée, l'appui de 1,5 s ne fait rien :
acquitter d'abord pour entrer dans les réglages. Seule exception, une erreur d'horloge.

L'écran s'éteint après 30 s sans action, sauf pendant un mouvement, une
temporisation, un obstacle ou une erreur.

## Les réglages

Un appui bref passe au suivant. ⚠️ **Les dix valeurs ci-dessous ne sont
enregistrées qu'à la sortie de la dixième.** Après 30 s sans action, on sort sans
enregistrer : les valeurs changées servent jusqu'à la prochaine coupure de
courant, puis sont perdues.

| # | Réglage | À l'écran | Plage | Par défaut |
|---|---|---|---|---|
| 1, 2 | Heure et minute d'ouverture | `Ouv:` | 6 h à 9 h | 7 h 00 |
| 3, 4 | Heure et minute minimum de fermeture | `MinF:` | 15 h à 17 h | 16 h 00 |
| 5, 6 | Heure et minute maximum de fermeture | `MaxF:` | 0 h à 23 h | 23 h 00 |
| 7 | Seuil de lumière | `Seuil:` | 0 à 1023 | 100 |
| 8 | Temporisation de fermeture | `Tempo:` | 10 à 30 min | 10 min |
| 9 | Délai maximal d'ouverture | `T.ouv:` | 5 à 60 s | 15 s |
| 10 | Délai maximal de fermeture | `T.fer:` | 5 à 60 s | 30 s |

- **Heure minimum de fermeture** : sans elle, la porte se refermerait juste
  après l'ouverture, les matins d'hiver où il fait encore nuit.
- **Seuil** : comparer avec la lumière affichée (`Lum:`) à la tombée du jour.
  Sur l'installation de l'auteur, il est à 20 (relevé le 2026-12-23).
- **Temporisation** : l'allonger si les passages nuageux sont fréquents.

- **Délai maximal de fermeture** : à peine plus que la descente réelle. Trop long, une
  porte bloquée laisse la corde se dérouler toute, puis s'enrouler à l'envers, et la
  porte remonte. ⚠️ Avec le moteur de décembre 2026, la durée d'un trajet est à mesurer :
  régler les deux délais à cette durée plus 2 s, sans dépasser 11 s
  ([brief 0007](../contexte/briefs/0007-moteur-qui-force.md), essais D5 et D8).

### La date et l'heure

Après le dixième réglage, un appui bref passe au jour, puis au mois, à l'année, à
l'heure et à la minute.

- **L'horloge n'est réglée qu'à la sortie de la minute**, et seulement si l'une des cinq
  valeurs a été tournée. Après 30 s sans action, elle n'est pas touchée.
- **Donner l'heure de la montre.** Le passage à l'heure d'été et à l'heure d'hiver se
  fait seul.
- **Si l'horloge a perdu l'heure**, tourner au moins l'heure, sans quoi rien n'est
  enregistré. Une porte fermée s'ouvre alors, sauf pendant les heures de nuit.
- **Pendant une erreur d'horloge**, l'appui de 1,5 s ouvre directement ces réglages.

⚠️ Ne pas régler l'horloge entre 2 h et 3 h la nuit du changement d'heure d'octobre :
cette heure existe deux fois.

## L'écran

La première ligne montre tour à tour, 3 s chacun, l'heure, la lumière mesurée (`Lum:`)
et le moteur (`Mot:`) : son courant le plus fort et sa tension la plus basse pendant la
dernière marche. `Mot: ?` : pas de mesure. La seconde donne l'état de la porte, ou `Ferme dans … mn` pendant la
temporisation. `ERR OBSTACLE` passe avant `Ferme dans … mn`. Pendant une alerte, le
nom de l'alerte prend la première ligne.

| Message | Sens | Que faire |
|---|---|---|
| `ERR: CAPTEURS` / `2 actifs! 5s=OK` | les deux fins de course sont actives en même temps | vérifier les fins de course |
| `ERR: CAPTEUR` / `Fin course HS` | une fin de course ne répond pas, ou reste active sans la porte | vérifier la fin de course et la course de la porte |
| `ERR: HORLOGE` / `Heure aberrante` | l'année lue est hors de 2025-2099, ou le module ne répond pas | régler l'horloge au bouton, changer sa pile |
| `ERR: HORLOGE` / `RTC fige` | l'horloge n'avance plus | vérifier le module d'horloge |
| `ALERTE LUMIERE` | lumière nulle à 13 h, confirmée une minute après | vérifier le capteur ; l'alerte s'efface à 13 h le lendemain s'il répond |
| `ALERTE TENSION` | moins de 4,5 V sur l'Arduino, ou moins de 10,5 V au moteur en marche | vérifier l'alimentation, et le fil `VBS` du capteur de courant |
| `ALERTE COURANT` | le capteur de courant ne répond pas | vérifier ses fils ; l'alerte s'efface seule au mouvement suivant s'il répond |
| `ERR OBSTACLE` | délai dépassé pendant un mouvement | dégager la porte, puis appui bref |
| `ERR MOTEUR FORCE` | quelque chose retient le moteur | chercher ce qui coince, puis appui bref |

Pendant un mouvement, la seconde ligne dit le sens du moteur : `Ouverture...`,
`Fermeture...`, `Remontee...` avant une fermeture, `Verif. capteur` au démarrage,
`Descente...` avant une erreur.

⚠️ **Une erreur (`ERR:`) suspend l'ouverture et la fermeture automatiques**, jusqu'à
l'appui de 5 s.

- **Fin de course** : la porte ne bouge plus seule, même la nuit, car le programme ne
  sait plus où elle est. **LED rapide le soir : aller fermer la porte.**
- **Horloge** : la porte se ferme encore quand la nuit tombe, d'après la lumière
  seule, mais ne se rouvre pas : l'ouvrir par un appui bref.

⚠️ **Après l'appui de 5 s sur une erreur, la porte bouge**, sauf si la fin de course
haute est active en journée : elle refait la vérification du démarrage. Porte ouverte,
sur l'installation de l'auteur, c'est le cas courant, car elle redescend de quelques
centimètres une fois en haut. Si la panne est toujours là, l'erreur revient.

Une alerte ne suspend rien :

- **tension**, **courant** : la porte fonctionne comme d'habitude ;
- **lumière** : la porte se ferme à l'heure maximum, et non plus à la tombée du jour. Réparer le capteur avant d'acquitter : l'acquittement rend la
  main à la lumière.

L'écran montre à la fois l'alerte, en haut, et ce que fait la porte, en bas.

Le moteur est surveillé en permanence : il s'arrête à la fin de course ou au délai
maximal, même pendant les réglages, une erreur ou une alerte.

## La LED

| Clignotement | Sens |
|---|---|
| rapide (0,2 s) | erreur : `ERR: CAPTEURS`, `ERR: CAPTEUR`, `ERR: HORLOGE` |
| moyen (0,5 s) | l'horloge a perdu son alimentation : pile à changer |
| lent (1 s) | alerte : lumière, tension ou capteur de courant |
