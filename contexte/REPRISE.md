# Point de reprise — poulailler

> Où en est le projet, et par quoi reprendre.
>
> **Vérifié le : 2026-12-23**

---

## Où on en est

**En service, à faire évoluer.** La porte tourne chez l'auteur. Le programme est
la version 1.4.0, suivie de corrections non numérotées
([CHANGELOG](../CHANGELOG.md)) ; celles des briefs 0001 et 0002 sont téléversées
depuis le 2026-12-23. Il se compile avec PlatformIO.

Le projet a été fait avant le modèle de projet ; il y est raccordé depuis le
2026-12-22 ([journal](DECISIONS.md)). Il n'a donc ni ADR ni brief pour ce qui
précède : l'historique Git et le CHANGELOG en tiennent lieu. Le rangement n'a
touché ni au programme ni aux croquis d'essai.

## Par quoi reprendre

1. **L'écran pendant une alerte** — confier à Claude Code le
   [brief 0004](briefs/0004-ecran-alerte.md), qui traite Q12 et Q15.
2. **Les pannes restantes** — trancher Q10 et Q11.
3. **Les évolutions** — choisir ensuite parmi les idées ci-dessous.

## Questions ouvertes

Q1, Q2 et Q3 sont closes par le brief 0001 —
[retour](../retours/0001-retour-securite-porte.md) —, et Q13 par le brief 0002 —
[retour](../retours/0002-retour-acquittement-fins-de-course.md). Q10 et Q11 ont été
reproduites dans le simulateur ; Q4 vient d'une lecture du code.

| Question | Qui la tranche |
|---|---|
| **Q4** — Comment régler l'horloge sur place ? Aucun réglage ne le permet depuis la version 1.4.0, pas même pour l'heure d'été, et `test_rtc` ne règle qu'une horloge qui a perdu l'heure. Le programme refuse aussi toute année après 2030. Depuis le brief 0001, une horloge qui a perdu l'heure garde la porte fermée à chaque démarrage : la remettre à l'heure devient plus pressant | l'auteur |
| **Q5** — La correction du 9 février 2026 a-t-elle supprimé les fausses erreurs de fins de course ? Son commit dit « à valider terrain » | l'auteur, qui a la porte sous les yeux |
| **Q6** — Quelle alimentation est vraiment montée ? Fusible de 1 A dans [components_list](../docs/components_list.md), de 2 A dans [wiring_guide](../docs/wiring_guide.md). Le module d'horloge est en 5 V dans ce guide, et semble relié au 3,3 V sur le schéma du [magasin](MAGASIN.md) | l'auteur, boîtier ouvert |
| **Q7** — Faut-il décrire le montage réel ? [assembly_guide](../docs/assembly_guide.md) est générique ; les photos montrent un motoréducteur et un tambour en bois qui enroule une corde, dans le boîtier | l'auteur |
| **Q8** — Pour qui la porte est faite, et pourquoi. Le reste de l'intention est confirmé | l'auteur |
| **Q9** — Réécrire ou supprimer `test_complete`, écrit pour l'ancien bouton ([docs/testing](../docs/testing/README.md)) ? | l'auteur |
| **Q10** — Que faire la nuit pendant une erreur ? Horloge ou fins de course en panne, tout est suspendu : une porte ouverte le reste, ce que l'[intention](INTENTION.md) refuse. Avec une horloge en panne, la lumière pourrait encore commander la fermeture. Le démarrage et l'acquittement sont tranchés ([journal](DECISIONS.md)), sauf une horloge encore figée : acquittée, elle peut faire suivre son heure à la porte jusqu'au retour de l'erreur | l'auteur |
| **Q11** — Que faire si un obstacle empêche la fermeture à l'heure maximum ? Les nouveaux essais cessent avec cette minute ; si le capteur de lumière est éclairé ou en alerte, la porte reste entrouverte jusqu'au matin | l'auteur |
| **Q12** — Que montrer pendant une alerte ? Son message cache `ERR OBSTACLE` et la temporisation, et l'écran, une fois allumé, ne s'éteint plus avant l'acquittement. La porte bouge désormais pendant une alerte : un obstacle y passe inaperçu à l'écran | [brief 0004](briefs/0004-ecran-alerte.md) |
| **Q15** — Corriger les quatre avertissements du compilateur, puis les rendre bloquants comme dans mamoon et almanach ? Liste : [retour 0003](../retours/0003-retour-platformio.md) | [brief 0004](briefs/0004-ecran-alerte.md) |
| **Q16** — La porte ouverte redescend de quelques centimètres sous son poids, et libère la fin de course haute (observé par l'auteur, le 2026-12-23). Dans le simulateur, le programme s'en accommode : il se souvient que la porte est ouverte. Mais si elle descendait jusqu'en bas en journée, rien ne le signalerait. S'arrête-t-elle toujours d'elle-même, même après plusieurs heures ? | l'auteur, qui a la porte sous les yeux |

## Idées d'évolution

Reprises de l'ancien CHANGELOG, sans ordre ni engagement :

- alimentation solaire et batterie ;
- mode manuel permanent ; calibration automatique du seuil ;
- écran OLED ; affichage en français ou en anglais.

## Gestes de l'auteur en attente

- Décider du sort des trois `sauvegarde-nano-*.hex`, les programmes d'avant chaque
  brief, gardés hors de Git à la racine du dépôt.
- Dans le modèle : les actions GitHub `checkout@v4` et `setup-python@v5` visent une
  version de Node.js dépréciée ([retour 0003](../retours/0003-retour-platformio.md)).
- Partager le magasin, `Projets-Frederic/Poulailler`, avec qui en aura besoin.
