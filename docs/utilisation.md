# Se servir de la porte

> Ce que fait la porte, comment la régler, ce que disent l'écran et la LED.
> Écrit d'après le code de la version 1.4.0 et de ses corrections ultérieures
> ([CHANGELOG](../CHANGELOG.md)). Les défauts connus sont dans
> [REPRISE](../contexte/REPRISE.md).

## Ce que la porte fait seule

- **Ouverture** à l'heure réglée.
- **Fermeture à la nuit** : quand la lumière reste sous le seuil pendant toute
  la temporisation, et jamais avant l'heure minimum de fermeture. Si la lumière
  revient, la temporisation est annulée.
- **Fermeture de secours** à l'heure maximum, quelle que soit la lumière.
- **Obstacle** : si la fin de course n'est pas atteinte dans le délai réglé, le
  moteur s'arrête et l'écran affiche `ERR OBSTACLE`.

## Au démarrage

⚠️ À chaque mise sous tension, la porte bouge : elle se ferme complètement, puis
s'ouvre complètement, pour vérifier les deux fins de course. Elle **reste
fermée** dans deux cas :

- entre l'heure maximum de fermeture et l'heure d'ouverture ; elle s'ouvre alors
  à l'heure d'ouverture ;
- si l'horloge a perdu l'heure, même en plein jour, et à chaque mise sous tension
  jusqu'à ce qu'elle soit remise à l'heure. La LED clignote alors toutes les
  0,5 s, ou l'écran affiche `Heure aberrante`. Un appui bref ouvre la porte.

## L'encodeur

| Geste | Écran allumé | Écran éteint |
|---|---|---|
| Appui bref | ouvre ou ferme la porte ; après un obstacle, réessaie | rallume l'écran |
| Appui de 1,5 s | entre dans les réglages ; après un obstacle, efface l'erreur | rallume l'écran |
| Appui de 5 s | acquitte l'erreur ou l'alerte, et relance le mode automatique | de même |
| Rotation | change la valeur, dans un réglage seulement | — |

Tant qu'une erreur ou une alerte est affichée, l'appui de 1,5 s ne fait rien :
acquitter d'abord pour entrer dans les réglages.

L'écran s'éteint après 30 s sans action, sauf pendant un mouvement, une
temporisation, un obstacle ou une erreur.

## Les réglages

Un appui bref passe au suivant. ⚠️ **Les valeurs ne sont enregistrées qu'à la
sortie du dernier réglage.** Après 30 s sans action, on sort sans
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
  porte remonte. Sur l'installation de l'auteur, la descente prend 3 s et la montée
  4 s, pour une course de 50 cm et 80 cm de corde : **régler 6 s, pas davantage**.

**L'heure de l'horloge ne se règle pas avec l'encodeur.** Il faut passer par le
croquis d'essai [test_rtc](testing/test_codes/test_rtc/test_rtc.ino), puis
téléverser de nouveau le programme :

- si l'horloge a perdu l'heure, le croquis la règle sur l'heure de sa propre
  compilation : suivre les commandes de [code/CLAUDE.md](../code/CLAUDE.md) ;
- sinon, pour l'heure d'été par exemple, il ne change rien : il faut d'abord y
  écrire un réglage forcé, comme l'indique la fin du croquis.

## L'écran

La première ligne alterne l'heure et la lumière mesurée (`Lum:`) toutes les
3 s. La seconde donne l'état de la porte, ou `Ferme dans … mn` pendant la
temporisation. `ERR OBSTACLE` passe avant `Ferme dans … mn`. Pendant une alerte, le
nom de l'alerte prend la première ligne.

| Message | Sens | Que faire |
|---|---|---|
| `ERR: CAPTEURS` / `2 actifs! 5s=OK` | les deux fins de course sont actives en même temps | vérifier les fins de course |
| `ERR: CAPTEUR` / `Fin course HS` | une fin de course n'a pas répondu au démarrage | vérifier la fin de course et la course de la porte |
| `ERR: HORLOGE` / `Heure aberrante` | l'année lue est hors de 2025-2030 | régler l'horloge, changer sa pile |
| `ERR: HORLOGE` / `RTC fige` | l'horloge n'avance plus | vérifier le module d'horloge |
| `ALERTE LUMIERE` | lumière nulle à 13 h, confirmée une minute après | vérifier le capteur ; l'alerte s'efface à 13 h le lendemain s'il répond |
| `ALERTE TENSION` | moins de 4,5 V sur l'Arduino | vérifier l'alimentation |
| `ERR OBSTACLE` | délai dépassé pendant un mouvement | dégager la porte, puis appui bref |

⚠️ **Une erreur (`ERR:`) suspend l'ouverture et la fermeture automatiques**,
jusqu'à l'appui de 5 s. Une porte ouverte le reste, même la nuit.

⚠️ **Après l'appui de 5 s sur une erreur, la porte peut bouger.** Le programme
relit les fins de course :

- la porte est en haut ou en bas : elle ne bouge pas ; mais en haut, entre l'heure
  maximum de fermeture et l'heure d'ouverture, elle se ferme ;
- aucune fin de course n'est active : la porte refait la vérification du
  démarrage. C'est le cas courant porte ouverte sur l'installation de l'auteur, où
  la porte redescend de quelques centimètres une fois en haut : en journée, elle se
  ferme donc, puis se rouvre ;
- la panne est toujours là : l'erreur revient.

Une porte en bas en pleine journée attend un appui bref, ou l'ouverture du
lendemain. Si l'horloge est toujours en panne, ne pas compter sur la porte :
l'erreur revient et suspend tout.

Une alerte ne suspend rien :

- **tension** : la porte fonctionne comme d'habitude ;
- **lumière** : la fermeture à la nuit est remplacée par la fermeture de secours,
  à l'heure maximum. Réparer le capteur avant d'acquitter : l'acquittement rend la
  main à la lumière.

L'écran montre à la fois l'alerte, en haut, et ce que fait la porte, en bas.

Le moteur est surveillé en permanence : il s'arrête à la fin de course ou au délai
maximal, même pendant les réglages, une erreur ou une alerte.

## La LED

| Clignotement | Sens |
|---|---|
| rapide (0,2 s) | erreur : `ERR: CAPTEURS`, `ERR: CAPTEUR`, `ERR: HORLOGE` |
| moyen (0,5 s) | l'horloge a perdu son alimentation : pile à changer |
| lent (1 s) | alerte : lumière ou tension |
