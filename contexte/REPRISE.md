# Point de reprise — poulailler

> Où en est le projet, et par quoi reprendre.
>
> **Vérifié le : 2026-12-23**

---

## Où on en est

**En service, à faire évoluer.** La porte tourne chez l'auteur. Le programme est
la version 1.4.0, suivie de corrections non numérotées
([CHANGELOG](../CHANGELOG.md)) ; celles des briefs 0001, 0002 et 0004 sont
téléversées depuis le 2026-12-23. Il se compile avec PlatformIO.

Le projet a été fait avant le modèle de projet ; il y est raccordé depuis le
2026-12-22 ([journal](DECISIONS.md)). Il n'a donc ni ADR ni brief pour ce qui
précède : l'historique Git et le CHANGELOG en tiennent lieu. Le rangement n'a
touché ni au programme ni aux croquis d'essai.

## Par quoi reprendre

L'appareil est déposé, sur le banc, depuis le 2026-12-23. Tout ce qui demande de
l'ouvrir se fait avant la repose.

1. **L'horloge et les essais au banc** — [brief 0006](briefs/0006-horloge.md) : Q4.
   Il porte aussi les essais matériels du brief 0005, exécuté mais pas téléversé.
2. **Au banc** — Q6, le cavalier du module moteur (Q16), la pile de l'horloge.
3. **Avant de rattacher la corde** — les deux délais maximaux à 6 s.
4. **Après la repose** — observer la porte ouverte en fin de journée (Q16).

## Questions ouvertes

Closes : Q1 à Q3 par le brief 0001, Q13 par le 0002, Q14 par le 0003, Q12 et Q15 par
le 0004, Q9 à Q11 par le 0005. Les retours sont dans `retours/`.

| Question | Qui la tranche |
|---|---|
| **Q4** — Comment régler l'horloge sur place ? Aucun réglage ne le permet depuis la version 1.4.0, pas même pour l'heure d'été, et `test_rtc` ne règle qu'une horloge qui a perdu l'heure. Le programme refuse aussi toute année après 2030. Depuis le brief 0001, une horloge qui a perdu l'heure garde la porte fermée à chaque démarrage : la remettre à l'heure devient plus pressant | l'auteur |
| **Q5** — La correction du 9 février 2026 a-t-elle supprimé les fausses erreurs de fins de course ? Son commit dit « à valider terrain » | l'auteur, qui a la porte sous les yeux |
| **Q6** — Quelle alimentation est vraiment montée ? Fusible de 1 A dans [components_list](../docs/components_list.md), de 2 A dans [wiring_guide](../docs/wiring_guide.md). Le module d'horloge est en 5 V dans ce guide, et semble relié au 3,3 V sur le schéma du [magasin](MAGASIN.md) | l'auteur, boîtier ouvert |
| **Q7** — Faut-il décrire le montage réel ? [assembly_guide](../docs/assembly_guide.md) est générique ; les photos montrent un motoréducteur et un tambour en bois qui enroule une corde, dans le boîtier | l'auteur |
| **Q8** — Pour qui la porte est faite, et pourquoi. Le reste de l'intention est confirmé | l'auteur |
| **Q16** — La porte ouverte redescend de quelques centimètres sous son poids, et libère la fin de course haute (observé par l'auteur, le 2026-12-23). Dans le simulateur, le programme s'en accommode : il se souvient que la porte est ouverte. Mais si elle descendait jusqu'en bas en journée, rien ne le signalerait. S'arrête-t-elle toujours d'elle-même, même après plusieurs heures ? | l'auteur, qui a la porte sous les yeux |
| **Q17** — Une fin de course basse muette, porte fermée : toute la nuit, la porte remonte et redescend toutes les 10 min, puisque rien ne dit qu'elle est fermée. Faut-il limiter le nombre d'essais ? | l'auteur, si le cas se présente |

## Idées d'évolution

Reprises de l'ancien CHANGELOG, sans ordre ni engagement :

- alimentation solaire et batterie ;
- mode manuel permanent ; calibration automatique du seuil ;
- écran OLED ; affichage en français ou en anglais.

## Gestes de l'auteur en attente

- Décider du sort des quatre `sauvegarde-nano-*.hex`, les programmes d'avant chaque
  brief, gardés hors de Git à la racine du dépôt.
- Dans le modèle : les actions GitHub `checkout@v4` et `setup-python@v5` visent une
  version de Node.js dépréciée ([retour 0003](../retours/0003-retour-platformio.md)).
- Partager le magasin, `Projets-Frederic/Poulailler`, avec qui en aura besoin.
