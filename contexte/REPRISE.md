# Point de reprise — poulailler

> Où en est le projet, et par quoi reprendre.
>
> **Vérifié le : 2026-12-24**

---

## Où on en est

**Déposé, moteur en panne.** L'appareil est sur le banc depuis le 2026-12-23, avec la
version 1.5.0 téléversée. ⚠️ **Rien ne ferme la porte : la fermer à la main chaque
soir.** Le moteur est en court-circuit ; il est remplacé, et l'alimentation avec lui
([journal](DECISIONS.md)). Le programme se compile avec PlatformIO.

Le projet a été fait avant le modèle de projet ; il y est raccordé depuis le
2026-12-22 ([journal](DECISIONS.md)). Il n'a donc ni ADR ni brief pour ce qui
précède : l'historique Git et le CHANGELOG en tiennent lieu. Le rangement n'a
touché ni au programme ni aux croquis d'essai.

## Par quoi reprendre

L'appareil est déposé, sur le banc, depuis le 2026-12-23. Tout ce qui demande de
l'ouvrir se fait avant la repose.

1. **Le moteur qui force** — [brief 0007](briefs/0007-moteur-qui-force.md), à exécuter.
2. **Le matériel, par l'auteur** — moteur à commander, pièces du fusible à imprimer
   ([magasin](MAGASIN.md)), alimentation et capteur à câbler
   ([wiring_guide](../docs/wiring_guide.md)). Puis les essais D du brief 0007.
3. **Clore le brief 0006** — modes d'emploi, glossaire et journal des versions, par
   Cowork.
4. **Après la repose** — les essais R du brief 0007 (Q16).

## Questions ouvertes

Closes : Q6 le 2026-12-24, l'alimentation étant refaite ; Q1 à Q3 par le brief 0001, Q13 par le 0002, Q14 par le 0003, Q12 et Q15 par
le 0004, Q9 à Q11 par le 0005. Les retours sont dans `retours/`.

| Question | Qui la tranche |
|---|---|
| **Q4** — Régler l'horloge sur place : fait par le brief 0006, essayé au banc ; se ferme avec lui | Cowork |
| **Q5** — La correction du 9 février 2026 a-t-elle supprimé les fausses erreurs de fins de course ? Son commit dit « à valider terrain » | l'auteur, qui a la porte sous les yeux |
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
