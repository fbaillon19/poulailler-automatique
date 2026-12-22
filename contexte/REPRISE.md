# Point de reprise — poulailler

> Où en est le projet, et par quoi reprendre.
>
> **Vérifié le : 2026-12-22**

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

1. **L'intention** — confirmer ou corriger [INTENTION.md](INTENTION.md) (Q8).
2. **La sécurité** — Q1, Q2 et Q3 touchent à ce que la porte doit garantir. Les
   éprouver sur le matériel, puis en faire le premier brief.
3. **Les évolutions** — choisir ensuite parmi les idées ci-dessous.

## Questions ouvertes

Q1 à Q4 viennent d'une lecture du code, le 2026-12-22. ⚠️ Non vérifié sur le
matériel.

| Question | Qui la tranche |
|---|---|
| **Q1** — Le moteur peut-il continuer sans surveillance ? `loop()` n'appelle `gererMouvementPorte()` qu'en mode normal et sans erreur. Si une alerte survient ou si on entre dans les réglages pendant un mouvement, ni les fins de course ni le délai maximal ne sont plus lus, et rien n'arrête le moteur tant que cela dure. Une baisse de tension au démarrage du moteur pourrait suffire | un essai, moteur séparé du mécanisme, puis un brief |
| **Q2** — Que faire après une coupure de courant nocturne ? Au retour du courant, la porte se ferme puis s'ouvre. Entre minuit et l'heure d'ouverture, rien ne la referme avant le soir suivant | l'auteur |
| **Q3** — Une alerte doit-elle suspendre la fermeture ? Les commentaires du code parlent de « fonctionnement dégradé », mais `loop()` suspend toute l'automatique : une alerte de tension laisse la porte ouverte la nuit | l'auteur |
| **Q4** — Comment régler l'horloge sur place ? Aucun réglage ne le permet depuis la version 1.4.0, pas même pour l'heure d'été. Le programme refuse aussi toute année après 2030 | l'auteur |
| **Q5** — La correction du 9 février 2026 sur les fins de course a-t-elle fait ses preuves ? Son commit dit « à valider terrain » | l'auteur, qui a la porte sous les yeux |
| **Q6** — Quelle alimentation est vraiment montée ? Fusible de 1 A dans [components_list](../docs/components_list.md), de 2 A dans [wiring_guide](../docs/wiring_guide.md). Le module d'horloge est en 5 V dans ce guide, et semble relié au 3,3 V sur le schéma du [magasin](MAGASIN.md) | l'auteur, boîtier ouvert |
| **Q7** — Faut-il décrire le montage réel ? [assembly_guide](../docs/assembly_guide.md) est générique ; les photos montrent un motoréducteur et un tambour en bois qui enroule une corde, dans le boîtier | l'auteur |
| **Q8** — L'intention, le critère et ce que le projet n'est pas | l'auteur |
| **Q9** — Réécrire ou supprimer `test_complete`, écrit pour l'ancien bouton ([docs/testing](../docs/testing/README.md)) ? | l'auteur |

## Idées d'évolution

Reprises de l'ancien CHANGELOG, sans ordre ni engagement :

- commande à distance par wifi (ESP32), application mobile, notification en cas
  d'erreur ;
- alimentation solaire et batterie ;
- capteur de température ; historique des ouvertures et des fermetures ;
- mode manuel permanent ; calibration automatique du seuil ;
- écran OLED ; affichage en français ou en anglais.

## Gestes de l'auteur en attente

- **Révoquer le jeton GitHub** qui figure en clair dans la configuration Git de
  l'ancien dossier, sur le Google Drive.
- Terminer le raccordement, depuis le dossier du modèle, avec `adopter.sh`, puis
  pousser.
- Une fois le nouveau dépôt poussé, supprimer l'ancien dossier,
  `Electronique/Projets/Poulailler`, après en avoir sorti le dessin d'origine
  du schéma ([MAGASIN](MAGASIN.md)).
- Partager le magasin, `Projets-Frederic/Poulailler`, avec qui en aura besoin.
