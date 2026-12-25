# GLOSSAIRE.md — Les mots de poulailler

> Un mot, un sens. Ce document dit **quel mot désigne quoi** dans les documents,
> les briefs, les retours et les échanges, et quels mots ne s'emploient pas parce
> qu'ils désignent deux choses. Il ne décrit pas les choses : il renvoie au
> document qui les décrit — [METHODE.md](METHODE.md) §1.
>
> Tenu par Cowork, mis à jour dans le commit qui introduit ou précise un terme —
> [METHODE.md](METHODE.md) §8.
>
> **Mis à jour le : 2026-12-25** (briefs 0006 et 0007)

---

## Le projet

| Terme | Sens | Ne pas dire |
|---|---|---|
| **poulailler** | le projet, et ce dépôt — [INTENTION](INTENTION.md) | — |
| **le magasin** | le dossier `Projets-Frederic/Poulailler` du Google Drive, où vit ce qui n'entre pas au dépôt — [METHODE](METHODE.md) §2 | « le Drive » seul, qui est le service entier |

## La porte

Ce que fait chaque chose est dans [utilisation](../docs/utilisation.md). Le code
du programme a des identifiants français ; ils sont donnés quand ils diffèrent.

| Terme | Sens | Ne pas dire |
|---|---|---|
| **la fin de course** haute, basse | le contact qui dit la porte ouverte, ou fermée — `FIN_COURSE_HAUT`, `FIN_COURSE_BAS` | « le capteur » seul, qui peut être celui de lumière |
| **le seuil** | la valeur de lumière sous laquelle il fait nuit — `seuilLumiere` | — |
| **la temporisation** | l'attente entre la nuit détectée et la fermeture — `tempoFermetureMinutes` | « le délai », qui est celui du moteur |
| **le délai maximal** | la durée au-delà de laquelle un mouvement est arrêté — `timeoutOuverture`, `timeoutFermeture` | « la temporisation » |
| **les heures de nuit** | de l'heure maximum de fermeture à l'heure d'ouverture, d'après l'horloge seule | « la nuit » seule, que le programme déduit de la lumière |
| **un obstacle** | un mouvement arrêté avant sa fin de course, par le délai maximal ou parce que le moteur force — `ERREUR_OBSTACLE` | — |
| **le moteur force** | son courant reste trop fort : quelque chose le retient | « le moteur bloque », qui peut se dire de la porte |
| **le capteur de courant** | l'INA226, qui mesure ce que prend le moteur | « le capteur » seul |
| **le relevé** | le courant et la tension du moteur pendant sa dernière marche, à l'écran sous `Mot:` | « la mesure », qui est une lecture parmi d'autres |
| **une erreur** | une panne des fins de course ou de l'horloge — `ERREUR_…` | « une alerte » |
| **une alerte** | un défaut de lumière, de tension ou du capteur de courant — `ALERTE_…` | « une erreur » |
| **la butée** | la fin de course atteinte alors que le moteur tourne encore | — |
| **collée**, **muette** | se dit d'une fin de course qui reste active sans la porte, ou qui ne s'active jamais | « en panne » seul, qui ne dit pas laquelle des deux |
| **la corde à reprendre** | la corde déroulée en trop par une fermeture bloquée | — |
| **la corde à l'envers** | la corde toute déroulée, que le tambour enroule dans l'autre sens : la porte remonte | — |
| **une remontée** | la montée qui reprend la corde avant une fermeture — `REMONTEE` | « une ouverture », qui laisse la porte en haut |
| **une ouverture due** | l'ouverture du matin, tant qu'elle n'a pas été tentée, une heure au plus | — |
| **une heure fiable** | une heure que l'horloge n'a pas perdue, et dont le programme accepte l'année — `lostPower()`, `anneeRTCValide()` | — |
| **l'heure locale** | celle de la montre, que le programme déduit de l'horloge — `heureLocale()` | « l'heure » seule, quand l'horloge pourrait être en cause |
| **l'heure d'hiver** | UTC + 1, que l'horloge garde toute l'année | — |
| **le simulateur** | le programme réel, exécuté sur un ordinateur avec un Arduino et une porte simulés | « le banc », qui est du matériel |
| **acquitter** | effacer une erreur ou une alerte, par l'appui de 5 s | « réinitialiser » |
| **l'encodeur** | le bouton rotatif KY-040, qui tourne et s'enfonce | « le bouton », qui est l'ancien bouton-poussoir |

## La méthode

| Terme | Sens | Ne pas dire |
|---|---|---|
| **un brief** | un lot de travail confié, écrit par Cowork — [METHODE](METHODE.md) §3 | « une tâche », « un ticket » |
| **un retour** | la réponse de l'exécutant à un brief, critère par critère — [METHODE](METHODE.md) §3 | « un compte rendu » |
| **un ADR** | une décision d'architecture argumentée — [gabarit](gabarits/adr.md) | — |
| **le contradicteur** | l'agent qui relit un brief ou un ADR sans en avoir vu la rédaction — [CONTRADICTEUR](CONTRADICTEUR.md) | « le relecteur » |
| **la barrière** | `tools/coherence.py`, qui vérifie la méthode à chaque envoi — [METHODE](METHODE.md) §1 | — |
| **un composant** | un dossier de premier niveau qui a son propre `CLAUDE.md` — [README](../README.md) | « un module », qui est une unité de code |
| **l'auteur** | F. Baillon, qui arbitre — [METHODE](METHODE.md) §3 | « l'utilisateur » |
