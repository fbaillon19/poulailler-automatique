# INTENTION.md — Pourquoi poulailler existe

> **À lire avant tout arbitrage de conception.** Ce document dit à quoi sert
> poulailler et ce qui compte comme réussite. Les ADR, les briefs et les critères
> d'acceptation se vérifient contre lui : une décision techniquement défendable
> mais contraire à l'intention est une mauvaise décision.
>
> Rédigé le 2026-12-22 par Cowork, d'après l'ancienne documentation et le code.
> **Proposition : l'auteur ne l'a pas encore confirmée** —
> [REPRISE](REPRISE.md), Q8.

---

## Le critère

> **« Les poules sont enfermées chaque nuit, sans qu'on y pense. »** *(proposé)*

---

## Ce que poulailler est

Une porte automatique, pilotée par un petit boîtier électronique posé au
poulailler. Ce qu'elle fait en détail : [utilisation](../docs/utilisation.md).

*Pour qui, et pourquoi : à écrire.*

## Ce qui compte comme réussite

*Proposé, d'après ce que le programme cherche déjà à garantir :*

- la porte est fermée la nuit, même si le capteur de lumière se trompe ;
- elle ne se referme pas sur la journée : ni un nuage, ni un matin d'hiver
  encore noir ne la font fermer ;
- elle s'arrête sur un obstacle ;
- une panne se voit, et ne laisse pas les poules dehors ;
- tout se règle sur place, sans ordinateur.

## Ce que poulailler n'est pas

*À écrire.*
