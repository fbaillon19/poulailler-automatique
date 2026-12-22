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
