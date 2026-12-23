# Retour 0005 — Les pannes qui laissent la porte ouverte

> **Brief** : [0005](../contexte/briefs/0005-pannes-la-nuit.md) · **Exécutant** : Claude Code (2026-12-23) · **Commits** : `0f2e81b..f5eb54a`, branche `brief-0005`, plus celui de ce retour

P1 à P30 sont satisfaits dans le simulateur. **Rien n'a été téléversé**, et rien
n'est constaté sur la porte : les essais au banc sont au brief 0006.
L'intégration continue n'a pas tourné, la branche n'étant pas poussée.

## Critères

| # | Résultat | Commande | Instrument | Sortie |
|---|---|---|---|---|
| P1 | satisfait — erreur entre 28 et 33 s, moteur jamais lancé | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P1` |
| P2 | satisfait — erreur dans la minute, porte crue ouverte | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P2` |
| P3 | satisfait — porte en haut et en bas | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P3` |
| P4 | satisfait — passait déjà | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P4` |
| P5 | satisfait — basse toujours collée, puis décollée | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P5` |
| P6 | satisfait — l'erreur se lève seule, porte fermée à 16 h 12 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P6` |
| P7 | satisfait — haute collée détectée | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P7` |
| P8 | satisfait — quatre cas ; le premier passait déjà | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P8` |
| P9 | satisfait — année 2000 : la lumière ferme, la porte ne se rouvre pas | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P9` |
| P10 | satisfait — horloge figée | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P10` |
| P11 | satisfait — horloge absente, année lue valide | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P11` |
| P12 | satisfait — deux cas, lumière à 800 et basse | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P12` |
| P13 | satisfait — ouverte à 7 h 03 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P13` |
| P14 | satisfait — l'erreur remplace l'alerte | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P14` |
| P15 | satisfait — fermée à 16 h 30 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P15` |
| P16 | satisfait — fermée à 16 h 30 | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P16` |
| P17 | satisfait — les deux ordres | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P17` |
| P18 | satisfait — fermée en moins de 12 min | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P18` |
| P19 | satisfait — fermée après 10 min | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P19` |
| P20 | satisfait — aucune montée pendant une descente | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P20` |
| P21 | satisfait — délai de 30 s | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P21` |
| P22 | satisfait — essais 5, 20, 40 et 58 s avant 7 h | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P22` |
| P23 | satisfait — la descente reprend | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P23` |
| P24 | satisfait — appui bref : la porte s'ouvre | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P24` |
| P25 | satisfait — passait déjà | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P25` |
| P26 | satisfait — passait déjà | `make -C code/essais` | simulateur (`g++`, Apple clang 21.0.0, macOS) | `OK P26` |
| P27 | satisfait — les 52 cas passent ; seuls A2, A6 et A11 ont changé, comme prévu | `make -C code/essais` | simulateur | `89 cas, 0 échec(s)` |
| P28 | satisfait | voir ci-dessous | simulateur | les deux sorties ci-dessous |
| P29 | satisfait — aucun avertissement ; 20 098 octets avant, 22 286 après (+2 188), mémoire vive 569 puis 607 ; `test_rtc` 11 876 | `pio run -d code -v`, `code/.pio` effacé avant ; puis `test_rtc` comme au [retour 0003](0003-retour-platformio.md) | PlatformIO Core 6.1.19 | code 0 les deux fois, avec `-Werror` |
| P30 | satisfait | `git ls-files docs/testing/test_codes \| grep -c test_complete` | Git | `0` |

### P28 — avant

Les essais et le simulateur du lot, sur le programme d'avant (`943828b`) :

```bash
d=$(mktemp -d)
git archive f5eb54a code/essais | tar -x -C "$d"
git archive 943828b code/poulailler_automatique | tar -x -C "$d"
make -C "$d/code/essais"
```

`89 cas, 35 échec(s)` : les trois cas existants modifiés (A2, A6, A11), et ceux
de la liste qui suit. P1 à P26 concordent avec la colonne « Avant » du brief.

```text
ÉCHEC P1   basse collée en journée
        attendu : ERREUR_CAPTEUR_FIN_COURSE_HS
        constaté : 14:00:33 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
ÉCHEC P2   basse collée avant la fermeture
        attendu : erreur dans la minute
        constaté : 16:10:55 hauteur=47.5cm porteOuverte=0 moteur=0 etat=0 erreur=0
        attendu : porteOuverte vrai
        constaté : 16:10:55 hauteur=47.5cm porteOuverte=0 moteur=0 etat=0 erreur=0
ÉCHEC P3   démarrage de nuit, basse collée, porte en haut
        attendu : erreur de fin de course, moteur arrêté
        constaté : 02:02:03 hauteur=47.5cm porteOuverte=0 moteur=0 etat=0 erreur=0
ÉCHEC P3   démarrage de nuit, basse collée, porte en bas
        attendu : erreur de fin de course, moteur arrêté
        constaté : 02:02:03 hauteur=0.0cm porteOuverte=0 moteur=0 etat=0 erreur=0
OK    P4   démarrage sain à 2 h
OK    P4   démarrage sain à 12 h
ÉCHEC P5   acquittement, basse toujours collée
        attendu : erreurActuelle = 2
        constaté : 12:00:59 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
        attendu : erreurActuelle = 2
        constaté : 12:01:44 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
ÉCHEC P5   acquittement, basse décollée
        attendu : erreurActuelle = 2
        constaté : 12:00:59 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
ÉCHEC P6   une poule sur la basse
        attendu : erreur après 60 s
        constaté : 12:01:19 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
ÉCHEC P7   haute collée, porte fermée
        attendu : erreurActuelle = 1
        constaté : 02:00:43 hauteur=0.0cm porteOuverte=0 moteur=0 etat=0 erreur=0
OK    P8   porte tombée après un obstacle
ÉCHEC P8   obstacle puis basse collée
        attendu : erreur de fin de course, moteur arrêté
        constaté : 12:01:14 hauteur=30.0cm porteOuverte=0 moteur=0 etat=0 erreur=0
        attendu : porteOuverte vrai
        constaté : 12:01:14 hauteur=30.0cm porteOuverte=0 moteur=0 etat=0 erreur=0
ÉCHEC P8   porte tombée la nuit
        attendu : obstacle à 23 h
        constaté : 23:01:00 hauteur=50.0cm porteOuverte=1 moteur=1 etat=2 erreur=0
        attendu : pas ouverte de plus de 20 % (vu 50.000000 cm)
        constaté : 23:13:01 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
        attendu : porte fermée 12 min après
        constaté : 23:13:01 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
ÉCHEC P8   porte tombée la nuit, basse collée
        attendu : obstacle à 23 h
        constaté : 23:01:00 hauteur=50.0cm porteOuverte=1 moteur=1 etat=2 erreur=0
        attendu : erreur de fin de course, moteur arrêté
        constaté : 23:13:01 hauteur=50.0cm porteOuverte=0 moteur=0 etat=0 erreur=0
        attendu : porte en bas à la fin
        constaté : 23:13:01 hauteur=50.0cm porteOuverte=0 moteur=0 etat=0 erreur=0
ÉCHEC P9   année 2000 : la lumière ferme
        attendu : porte fermée 12 min après la lumière basse
        constaté : 18:12:00 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=3
        attendu : porte fermée 12 h après le retour de la lumière
        constaté : 06:12:00 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=3
ÉCHEC P10  horloge figée : la lumière ferme
        attendu : porte fermée 12 min après
        constaté : 12:00:09 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=4
ÉCHEC P11  horloge absente au démarrage (processus interrompu)
ÉCHEC P12  obstacle de nuit, lumière à 800
        attendu : 9 à 13 essais en 2 h (vu 1)
        constaté : 00:58:00 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
        attendu : jamais de montée pendant une descente (vu 1210 ms)
        constaté : 00:58:00 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
        attendu : porte fermée moins de 12 min après le déblocage
        constaté : 01:10:00 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
ÉCHEC P12  obstacle de nuit, lumière basse
        attendu : 9 à 13 essais en 2 h (vu 7)
        constaté : 00:58:00 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
        attendu : 590 s entre deux essais (vu 420 s)
        constaté : 00:58:00 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
        attendu : jamais de montée pendant une descente (vu 1210 ms)
        constaté : 00:58:00 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
        attendu : porte fermée moins de 12 min après le déblocage
        constaté : 01:10:00 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
ÉCHEC P13  obstacle jusqu'au matin
        attendu : porte ouverte à 7 h 03
        constaté : 07:03:00 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
ÉCHEC P14  basse collée pendant une alerte
        attendu : erreurActuelle = 2
        constaté : 12:01:40 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=11
ÉCHEC P15  ouverture bloquée le matin
        attendu : porte fermée à 16 h 30
        constaté : 16:30:00 hauteur=20.4cm porteOuverte=0 moteur=0 etat=3 erreur=0
ÉCHEC P16  haute muette
        attendu : porte fermée à 16 h 30
        constaté : 16:30:00 hauteur=47.5cm porteOuverte=0 moteur=0 etat=3 erreur=0
ÉCHEC P17  fin de course puis horloge
        attendu : erreurActuelle = 2
        constaté : 01:00:53 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
        attendu : l'erreur de fin de course garde la place
        constaté : 02:00:53 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=3
ÉCHEC P17  horloge puis fin de course
        attendu : erreurActuelle = 2
        constaté : 12:00:59 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=3
        attendu : l'erreur de fin de course garde la place
        constaté : 13:00:59 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=3
ÉCHEC P18  obstacle de nuit, appui de 1,5 s
        attendu : obstacle à 23 h
        constaté : 23:01:00 hauteur=50.0cm porteOuverte=1 moteur=1 etat=2 erreur=0
        attendu : porte fermée moins de 12 min après
        constaté : 23:13:01 hauteur=50.0cm porteOuverte=1 moteur=0 etat=0 erreur=0
ÉCHEC P19  ouverte à la main la nuit
        attendu : porte fermée 11 min après
        constaté : 01:11:00 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
ÉCHEC P20  obstacle le soir, essais à la lumière
        attendu : jamais de montée pendant une descente (vu 1210 ms)
        constaté : 22:00:00 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
ÉCHEC P21  délai de fermeture de 30 s
        attendu : porte fermée 13 min après le déblocage
        constaté : 03:13:00 hauteur=50.0cm porteOuverte=1 moteur=0 etat=3 erreur=0
ÉCHEC P22  essai 5 s avant l'ouverture
        attendu : un essai lancé avant 7 h
        constaté : 07:00:00 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
ÉCHEC P22  essai 20 s avant l'ouverture
        attendu : un essai lancé avant 7 h
        constaté : 07:00:00 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
ÉCHEC P22  essai 40 s avant l'ouverture
        attendu : un essai lancé avant 7 h
        constaté : 07:00:00 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
ÉCHEC P22  essai 58 s avant l'ouverture
        attendu : un essai lancé avant 7 h
        constaté : 07:00:00 hauteur=47.5cm porteOuverte=1 moteur=0 etat=0 erreur=0
ÉCHEC P23  basse active 0,3 s pendant la descente
        attendu : porte fermée 20 s après
        constaté : 12:00:40 hauteur=29.2cm porteOuverte=0 moteur=0 etat=0 erreur=0
ÉCHEC P24  appui bref, basse collée
        attendu : porte ouverte après l'appui bref
        constaté : 12:00:27 hauteur=47.5cm porteOuverte=0 moteur=0 etat=0 erreur=0
OK    P25  haute collée, porte ouverte
OK    P26  temporisation à cheval sur 23 h
89 cas, 35 échec(s)
```

### P28 — après

`make -C code/essais` sur `f5eb54a`, code de sortie 0 :

```text
OK    P1   basse collée en journée
OK    P2   basse collée avant la fermeture
OK    P3   démarrage de nuit, basse collée, porte en haut
OK    P3   démarrage de nuit, basse collée, porte en bas
OK    P4   démarrage sain à 2 h
OK    P4   démarrage sain à 12 h
OK    P5   acquittement, basse toujours collée
OK    P5   acquittement, basse décollée
OK    P6   une poule sur la basse
OK    P7   haute collée, porte fermée
OK    P8   porte tombée après un obstacle
OK    P8   obstacle puis basse collée
OK    P8   porte tombée la nuit
OK    P8   porte tombée la nuit, basse collée
OK    P9   année 2000 : la lumière ferme
OK    P10  horloge figée : la lumière ferme
OK    P11  horloge absente au démarrage
OK    P12  obstacle de nuit, lumière à 800
OK    P12  obstacle de nuit, lumière basse
OK    P13  obstacle jusqu'au matin
OK    P14  basse collée pendant une alerte
OK    P15  ouverture bloquée le matin
OK    P16  haute muette
OK    P17  fin de course puis horloge
OK    P17  horloge puis fin de course
OK    P18  obstacle de nuit, appui de 1,5 s
OK    P19  ouverte à la main la nuit
OK    P20  obstacle le soir, essais à la lumière
OK    P21  délai de fermeture de 30 s
OK    P22  essai 5 s avant l'ouverture
OK    P22  essai 20 s avant l'ouverture
OK    P22  essai 40 s avant l'ouverture
OK    P22  essai 58 s avant l'ouverture
OK    P23  basse active 0,3 s pendant la descente
OK    P24  appui bref, basse collée
OK    P25  haute collée, porte ouverte
OK    P26  temporisation à cheval sur 23 h
89 cas, 0 échec(s)
```

## Le simulateur

La correction de Cowork n'étant pas fournie, ces choix sont les miens :

- la porte redescend de 5 % à 1 cm/s, moteur arrêté ;
- le tambour s'arrête quand la porte bute en haut, dans un sens comme dans
  l'autre ;
- « porte ouverte » ou « fermée » exige aussi que la porte soit à l'arrêt, ni en
  mouvement ni après un obstacle. Sans cela, P13 passait sur l'ancien programme :
  les réessais de la minute 23 h 00 enroulaient la corde à l'envers, et la porte
  se retrouvait en haut ;
- chaque essai est limité à 10 s.

## Choix d'implémentation

- **Ouverture due** : elle n'est armée que si l'horloge est présente et son année
  admise. Sinon une horloge aberrante qui affiche l'heure d'ouverture, acquittée
  dans l'heure, pourrait ouvrir la porte de nuit. Aucun essai ne le couvre.
- **Ouverture d'une porte déjà en haut** : la corde à reprendre est conservée,
  puisque rien n'a été enroulé. C'est le cas après un arrêt pour corde à
  l'envers. Aucun essai ne le vise.

## Trouvé en chemin

Aucun de ces points n'a été corrigé. Ils viennent d'une lecture du code.

1. **Heure maximum égale à l'heure d'ouverture** : il n'y a alors pas d'heures de
   nuit, donc plus aucune fermeture forcée. Avant, la porte se fermait à cette
   minute. Le réglage le permet.
2. **Après un obstacle à l'ouverture, puis un appui de 1,5 s** : l'appui bref
   ferme la porte, alors qu'il l'ouvrait. La porte est désormais crue ouverte dès
   le début de l'ouverture.
3. **Boucle suspendue** pendant la vérification de la basse, comme pendant la
   calibration : ni le bouton ni la LED ne répondent, au plus le temps d'une
   montée et d'une descente.
4. **La corde à reprendre n'est pas gardée** après une coupure de courant.
5. **Après la vérification d'une basse collée**, la porte finit un peu plus bas
   qu'au départ, le moteur descendant plus vite qu'il ne monte ; la corde ainsi
   déroulée n'est pas retenue.
6. **Termes absents du glossaire** : « remontée », « corde à l'envers »,
   « ouverture due ».

## Questions laissées

### 2026-12-23

- La documentation est à mettre à jour par Cowork à la clôture, dont les renvois
  à `test_complete`. La barrière ne les signale pas.
- La corde à l'envers et les durées de course ne sont pas observées sur la porte.

### 2026-12-23, seconde passe — intégration continue

Branche poussée par l'auteur, à `30edc84`.
[Exécution 51390064544](https://github.com/fbaillon19/poulailler-automatique/actions/runs/51390064544),
lue par `gh run view --log` : réussie ; programme 22 286 octets, `test_rtc`
11 876, `89 cas, 0 échec(s)`, `0 signalement(s)`.
