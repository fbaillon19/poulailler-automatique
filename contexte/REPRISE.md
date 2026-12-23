# Point de reprise — poulailler

> Où en est le projet, et par quoi reprendre.
>
> **Vérifié le : 2026-12-23**

---

## Où on en est

**En service, à faire évoluer.** La porte tourne chez l'auteur. Le programme est
la version 1.4.0, suivie de corrections non numérotées
([CHANGELOG](../CHANGELOG.md)) ; celles du brief 0001 sont téléversées depuis le
2026-12-23.

Le projet a été fait avant le modèle de projet ; il y est raccordé depuis le
2026-12-22 ([journal](DECISIONS.md)). Il n'a donc ni ADR ni brief pour ce qui
précède : l'historique Git et le CHANGELOG en tiennent lieu. Le rangement n'a
touché ni au programme ni aux croquis d'essai.

## Par quoi reprendre

1. **Les fins de course et l'acquittement** — Q13, en brief 0002 : une porte
   ouverte peut encore le rester la nuit.
2. **PlatformIO** — Q14, à trancher.
3. **L'écran pendant une alerte** — Q12.
4. **Les pannes restantes** — trancher Q10 et Q11.
5. **Les évolutions** — choisir ensuite parmi les idées ci-dessous.

## Questions ouvertes

Q1, Q2 et Q3 sont closes par le brief 0001 —
[retour](../retours/0001-retour-securite-porte.md). Q10 et Q11 ont été reproduites
dans le simulateur ; Q4 vient d'une lecture du code.

| Question | Qui la tranche |
|---|---|
| **Q4** — Comment régler l'horloge sur place ? Aucun réglage ne le permet depuis la version 1.4.0, pas même pour l'heure d'été. Le programme refuse aussi toute année après 2030. Depuis le brief 0001, une horloge qui a perdu l'heure garde la porte fermée à chaque démarrage : la remettre à l'heure devient plus pressant | l'auteur |
| **Q5** — La correction du 9 février 2026 a-t-elle supprimé les fausses erreurs de fins de course ? Son commit dit « à valider terrain ». À traiter avec Q13 | l'auteur, qui a la porte sous les yeux |
| **Q6** — Quelle alimentation est vraiment montée ? Fusible de 1 A dans [components_list](../docs/components_list.md), de 2 A dans [wiring_guide](../docs/wiring_guide.md). Le module d'horloge est en 5 V dans ce guide, et semble relié au 3,3 V sur le schéma du [magasin](MAGASIN.md) | l'auteur, boîtier ouvert |
| **Q7** — Faut-il décrire le montage réel ? [assembly_guide](../docs/assembly_guide.md) est générique ; les photos montrent un motoréducteur et un tambour en bois qui enroule une corde, dans le boîtier | l'auteur |
| **Q8** — Pour qui la porte est faite, et pourquoi. Le reste de l'intention est confirmé | l'auteur |
| **Q9** — Réécrire ou supprimer `test_complete`, écrit pour l'ancien bouton ([docs/testing](../docs/testing/README.md)) ? | l'auteur |
| **Q10** — Que faire la nuit pendant une erreur ? Horloge ou fins de course en panne, tout est suspendu : une porte ouverte le reste, ce que l'[intention](INTENTION.md) refuse. Avec une horloge en panne, la lumière pourrait encore commander la fermeture. Le cas du démarrage est tranché ([journal](DECISIONS.md)) | l'auteur |
| **Q11** — Que faire si un obstacle empêche la fermeture à l'heure maximum ? Les nouveaux essais cessent avec cette minute ; si le capteur de lumière est éclairé ou en alerte, la porte reste entrouverte jusqu'au matin | l'auteur |
| **Q12** — Que montrer pendant une alerte ? Son message cache `ERR OBSTACLE` et la temporisation, et l'écran, une fois allumé, ne s'éteint plus avant l'acquittement. La porte bouge désormais pendant une alerte : un obstacle y passe inaperçu à l'écran | l'auteur |
| **Q13** — Comment sortir d'une erreur de fin de course ? L'appui de 5 s ouvre aussi les réglages, et n'actualise pas ce que le programme croit de la position : une porte ouverte peut être crue fermée, et rester ouverte la nuit. En attendant : couper et remettre le courant une fois la panne réparée. Causes : [retour](../retours/0001-retour-securite-porte.md), troisième passe | un brief |
| **Q14** — Passer de l'IDE Arduino à PlatformIO, comme les autres projets ? Avis de Cowork : oui, dans un brief à part, pour figer les bibliothèques et compiler à chaque envoi | l'auteur |

## Idées d'évolution

Reprises de l'ancien CHANGELOG, sans ordre ni engagement :

- alimentation solaire et batterie ;
- mode manuel permanent ; calibration automatique du seuil ;
- écran OLED ; affichage en français ou en anglais.

## Gestes de l'auteur en attente

- Décider du sort de `sauvegarde-nano-2026-12-23.hex`, le programme d'avant le
  brief 0001, gardé hors de Git à la racine du dépôt.
- Partager le magasin, `Projets-Frederic/Poulailler`, avec qui en aura besoin.
