# DECISIONS.md — Journal des décisions de poulailler

> **La plus récente en haut. On n'écrit pas le passé, on l'empile.**
>
> Une entrée n'est jamais modifiée ni supprimée. Si elle devient caduque, une
> nouvelle entrée est ajoutée et mentionne celle qu'elle remplace ; l'entrée
> dépassée reste en place, marquée `Remplacée par`.
>
> **Une entrée dit pourquoi et quand. Elle ne recopie pas ce qui a été décidé**
> quand ce contenu vit dans un document vivant : elle y renvoie —
> [METHODE.md](METHODE.md) §1.

---

## Format

```
## AAAA-MM-JJ — Titre
**Contexte** — le problème, en deux ou trois phrases.
**Choix** — ce qui a été décidé, ou le lien vers le document qui le porte.
**Raison** — pourquoi celui-ci plutôt qu'un autre.
**Détail** — lien vers l'ADR, si applicable.
**Statut** — Actif | Remplacée par <date, titre>
```

---

## 2026-12-24 — Un capteur de courant arrête le moteur qui force

**Contexte** — Le moteur a grillé sans prévenir, sans doute après être resté bloqué
sous tension. Rien ne le mesurait.

**Choix** — Un INA226 mesure le courant et la tension du moteur, qui s'arrête dès qu'il
force. Si le capteur tombe en panne, une alerte se montre et la porte continue.

**Raison** — Une panne se voit ; et un capteur de plus ne doit pas pouvoir laisser les
poules dehors. L'auteur l'avait en stock. Le voltmètre-ampèremètre à afficheur, aussi
en stock, est écarté : il n'envoie rien à l'Arduino.

**Détail** — brief 0007.

**Statut** — Actif.

---

## 2026-12-24 — Nouveau moteur, et le 220 V sort du boîtier

**Contexte** — Sur le banc, le moteur en court-circuit faisait tomber le 12 V à 7,57 V
et le 5 V à 4,42 V.

**Choix** — Un motoréducteur Greartisan 12 V, 100 tr/min, à arbre centré ; un bloc
étanche 12 V 3 A hors du boîtier ; un convertisseur MP1584 pour le 5 V. Le câblage est
dans [wiring_guide](../docs/wiring_guide.md).

**Raison** — Un couple annoncé d'environ quatre fois le besoin, pour une porte d'un
kilogramme et un tambour de 18 mm. Le MP1584 plutôt que le LM2596, aussi en stock, dont
une pastille semble abîmée. La porte ira environ deux fois moins vite.

**Détail** — —

**Statut** — Actif.

---

## 2026-12-23 — L'heure d'été est automatique, et l'horloge se règle au bouton

**Contexte** — Remettre l'horloge à l'heure demandait de déposer l'appareil et de
téléverser un croquis.

**Choix** — La date et l'heure deviennent des réglages, et le programme passe seul à
l'heure d'été et à l'heure d'hiver.

**Raison** — [INTENTION](INTENTION.md) : tout se règle sur place, et on n'y pense
pas.

**Détail** — brief 0006.

**Statut** — Actif.

---

## 2026-12-23 — Les pannes de la nuit

**Contexte** — Une horloge en panne ou un obstacle à l'heure maximum laissait la
porte ouverte jusqu'au matin.

**Choix** — Horloge en panne : la lumière seule ferme la porte, qui ne se rouvre pas
sans l'auteur. Obstacle : un nouvel essai toutes les 10 min jusqu'à l'ouverture,
en remontant d'abord pour reprendre la corde. Fin de course en panne : la porte ne
bouge pas. Une porte ouverte à la main la nuit se referme après 10 min.

**Raison** — Une panne ne laisse pas les poules dehors. On accepte qu'un capteur de
lumière masqué, horloge en panne, ferme la porte en plein jour.

**Détail** — brief 0005.

**Statut** — Actif.

---

## 2026-12-23 — Une fin de course qui contredit le programme est une erreur

**Contexte** — La porte redescend un peu une fois ouverte. Une fin de course basse
collée passait alors pour une porte fermée, sans aucun signe.

**Choix** — La contradiction lève une erreur dès la journée, qui s'efface seule si
elle cesse. Au démarrage et après
un acquittement, la fin de course basse se vérifie en soulevant la porte ; en
journée, une porte en bas se rouvre donc après l'acquittement.

**Raison** — Une panne se voit.

**Détail** — brief 0005.

**Statut** — Actif.

---

## 2026-12-23 — L'écran montre la porte pendant une alerte

**Contexte** — Une alerte ne suspend plus la porte, mais son message cachait un
obstacle et une fermeture en préparation.

**Choix** — L'alerte tient sur la première ligne ; la seconde garde l'état de la
porte, où un obstacle passe toujours devant la temporisation, même sans alerte.
L'écran s'éteint comme d'habitude, sauf obstacle. Dans le même lot, les
avertissements du compilateur deviennent bloquants.

**Raison** — [INTENTION](INTENTION.md) : une panne se voit.

**Détail** — brief 0004.

**Statut** — Actif.

---

## 2026-12-23 — Le projet passera à PlatformIO

**Contexte** — Le programme se compile avec l'IDE Arduino, sans version fixe des
bibliothèques ; les autres projets de l'auteur sont sous PlatformIO.

**Choix** — Y passer, dans un brief à part, après le brief 0002 et avant celui de
l'écran.

**Raison** — Des bibliothèques figées pour une porte en service, une compilation
à chaque envoi, et les mêmes commandes partout.

**Détail** — —

**Statut** — Actif.

---

## 2026-12-23 — Acquitter une erreur relit la position de la porte

**Contexte** — L'acquittement effaçait l'erreur sans vérifier où était la porte :
ouverte, elle pouvait être crue fermée et le rester la nuit.

**Choix** — Le programme relit les fins de course. Si aucune ne dit où est la
porte, il relance la vérification du démarrage. Porte en haut pendant les heures
de nuit, il la ferme.

**Raison** — [INTENTION](INTENTION.md). On accepte que la porte bouge juste après
l'appui. « Attendre un appui bref » est écarté : la porte pourrait être oubliée
ouverte.

**Détail** — brief 0002.

**Statut** — Actif.

---

## 2026-12-23 — Horloge non fiable au démarrage : la porte reste fermée

**Contexte** — Si l'horloge a perdu l'heure, le programme ne sait pas s'il fait
nuit. Au retour du courant, la porte s'ouvrait et pouvait le rester.

**Choix** — Elle se ferme et le reste, quelle que soit l'heure.

**Raison** — Le critère de l'[intention](INTENTION.md). On accepte qu'une coupure
en journée, pile morte, enferme les poules jusqu'au passage de l'auteur.

**Détail** — brief 0001.

**Statut** — Actif.

---

## 2026-12-23 — Une alerte ne suspend plus la porte

**Contexte** — Une alerte de tension ou de lumière arrêtait toute l'automatique :
la porte restait ouverte la nuit.

**Choix** — La porte continue, sans se fier au capteur en cause. Tension : rien
ne change. Lumière : la fermeture se fait à l'heure maximum seulement. Les
erreurs ne sont pas concernées.

**Raison** — [INTENTION](INTENTION.md) : une panne ne laisse pas les poules
dehors. « Fermer et ne plus ouvrir » est écarté.

**Détail** — brief 0001.

**Statut** — Actif.

---

## 2026-12-23 — Après une coupure nocturne, la porte reste fermée

**Contexte** — Au retour du courant, la porte se fermait puis s'ouvrait à toute
heure ; après minuit, elle restait ouverte jusqu'au soir.

**Choix** — Pendant les heures de nuit ([glossaire](GLOSSAIRE.md)), elle se
ferme et le reste.

**Raison** — Le critère de l'intention. On accepte que la fin de course haute ne
soit vérifiée qu'à l'ouverture du matin.

**Détail** — brief 0001.

**Statut** — Actif.

---

## 2026-12-23 — L'intention est confirmée

**Contexte** — [INTENTION](INTENTION.md) était une proposition de Cowork.

**Choix** — L'auteur confirme le critère et les points de réussite, et dit ce que
le projet n'est pas.

**Raison** — Les arbitrages ont besoin d'une référence. Les idées d'évolution que
ces limites excluent quittent [REPRISE](REPRISE.md).

**Détail** — —

**Statut** — Actif.

---

## 2026-12-22 — Les images quittent le dépôt

**Contexte** — Quatre photos et deux schémas étaient suivis par Git, et le README
public les affichait.

**Choix** — Toutes vont au magasin ; leur place est dans [MAGASIN](MAGASIN.md).

**Raison** — La règle commune aux projets, plutôt qu'une exception. Le README sur
GitHub n'affiche donc plus de photo. L'historique Git garde les anciennes.

**Détail** — —

**Statut** — Actif.

---

## 2026-12-22 — Raccordement au modèle de projet

**Contexte** — poulailler existe depuis le 2025-09-03, avant le modèle. Son dépôt
vivait dans le Google Drive ; son README portait trois versions bout à bout, et
une partie de la documentation décrivait encore l'ancien bouton.

**Choix** — Le projet est raccordé, avec tout son historique : le dépôt est
`Projets/poulailler`, le magasin `Projets-Frederic/Poulailler`. Le dépôt GitHub
garde son nom, `poulailler-automatique`. Un seul README, en français ; les
versions anglaise et française de septembre 2025 et le guide de la version 1.4.0
sont supprimés, ce dernier remplacé par [utilisation](../docs/utilisation.md).
Aucun module du modèle ne correspond à l'IDE Arduino : aucun n'est choisi.

**Raison** — Reprendre une méthode éprouvée, sans perdre ce qui existe ni changer
un programme en service.

**Détail** — —

**Statut** — Actif.
