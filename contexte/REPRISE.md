# Point de reprise — poulailler

> Où en est le projet, et par quoi reprendre.
>
> **Vérifié le : 2026-12-23**

---

## Où on en est

**En service, à faire évoluer.** La porte tourne chez l'auteur. Le programme est
la version 1.4.0, suivie de quatre corrections non numérotées
([CHANGELOG](../CHANGELOG.md)).

Le projet a été fait avant le modèle de projet ; il y est raccordé depuis le
2026-12-22 ([journal](DECISIONS.md)). Il n'a donc ni ADR ni brief pour ce qui
précède : l'historique Git et le CHANGELOG en tiennent lieu. Le rangement n'a
touché ni au programme ni aux croquis d'essai.

## Par quoi reprendre

1. **La sécurité** — confier à Claude Code le
   [brief 0001](briefs/0001-securite-porte.md). Il traite Q1, et les décisions du
   2026-12-23 sur le démarrage et les alertes ([journal](DECISIONS.md)).
2. **L'écran pendant une alerte** — Q12, objet du brief suivant.
3. **Les pannes restantes** — trancher Q10 et Q11.
4. **Les évolutions** — choisir ensuite parmi les idées ci-dessous.

## Questions ouvertes

Q1 et Q4 viennent d'une lecture du code, le 2026-12-22. Q1, Q10 et Q11 ont été
reproduites le 2026-12-23 avec le programme exécuté sur un Arduino simulé.
⚠️ Non vérifié sur le matériel. Q2 et Q3 sont tranchées.

| Question | Qui la tranche |
|---|---|
| **Q1** — Le moteur peut continuer sans surveillance : pendant les réglages, une erreur ou une alerte, ni les fins de course ni le délai maximal ne sont lus. En attendant la correction : ne pas ouvrir les réglages pendant un mouvement ; si l'écran affiche une erreur ou une alerte, l'acquitter et attendre 30 s que les réglages se referment avant tout appui bref | [brief 0001](briefs/0001-securite-porte.md) |
| **Q4** — Comment régler l'horloge sur place ? Aucun réglage ne le permet depuis la version 1.4.0, pas même pour l'heure d'été. Le programme refuse aussi toute année après 2030 | l'auteur |
| **Q5** — La correction du 9 février 2026 sur les fins de course a-t-elle fait ses preuves ? Son commit dit « à valider terrain » | l'auteur, qui a la porte sous les yeux |
| **Q6** — Quelle alimentation est vraiment montée ? Fusible de 1 A dans [components_list](../docs/components_list.md), de 2 A dans [wiring_guide](../docs/wiring_guide.md). Le module d'horloge est en 5 V dans ce guide, et semble relié au 3,3 V sur le schéma du [magasin](MAGASIN.md) | l'auteur, boîtier ouvert |
| **Q7** — Faut-il décrire le montage réel ? [assembly_guide](../docs/assembly_guide.md) est générique ; les photos montrent un motoréducteur et un tambour en bois qui enroule une corde, dans le boîtier | l'auteur |
| **Q8** — Pour qui la porte est faite, et pourquoi. Le reste de l'intention est confirmé | l'auteur |
| **Q9** — Réécrire ou supprimer `test_complete`, écrit pour l'ancien bouton ([docs/testing](../docs/testing/README.md)) ? | l'auteur |
| **Q10** — Que faire la nuit pendant une erreur ? Horloge ou fins de course en panne, tout est suspendu : une porte ouverte le reste, ce que l'[intention](INTENTION.md) refuse. Avec une horloge en panne, la lumière pourrait encore commander la fermeture. Le cas du démarrage est tranché ([journal](DECISIONS.md)) | l'auteur |
| **Q11** — Que faire si un obstacle empêche la fermeture à l'heure maximum ? Les nouveaux essais cessent avec cette minute ; si le capteur de lumière est éclairé ou en alerte, la porte reste entrouverte jusqu'au matin | l'auteur |
| **Q12** — Que montrer pendant une alerte ? Son message cache `ERR OBSTACLE` et la temporisation, et l'écran, une fois allumé, ne s'éteint plus avant l'acquittement. Avec le brief 0001, la porte bougera pendant une alerte : un obstacle y passerait inaperçu à l'écran | l'auteur |

## Idées d'évolution

Reprises de l'ancien CHANGELOG, sans ordre ni engagement :

- alimentation solaire et batterie ;
- mode manuel permanent ; calibration automatique du seuil ;
- écran OLED ; affichage en français ou en anglais.

## Gestes de l'auteur en attente

- Partager le magasin, `Projets-Frederic/Poulailler`, avec qui en aura besoin.
