# METHODE.md — Comment on travaille dans poulailler

> Les règles qui valent pour tout le dépôt. Les règles techniques propres à un
> composant sont dans son `CLAUDE.md`.
>
> Issue du modèle de projet, lui-même tiré de la méthode de mamoon. Elle est
> commune aux projets issus du modèle : une modification faite ici remonte au
> modèle par une pull request, et celles des autres projets redescendent ici de
> même — [README du modèle](https://github.com/fbaillon19/model). Ce qui ne vaut
> que pour ce projet va dans un document à lui, pas ici.

---

## 1. Une information n'est écrite qu'à un seul endroit

**Non négociable.** Une information — un fait, un chiffre, une date, une règle,
une liste, un raisonnement — a **un** document propriétaire. Partout ailleurs, on
y renvoie par un lien.

- **Un renvoi dit où, pas quoi.** « Voir l'ADR-0001 », avec son lien, et non
  une reformulation suivie du lien : une paraphrase est une copie, et elle
  divergera comme une copie.
- **Un identifiant n'est pas une information, c'est une adresse.** Citer
  `ADR-0001` ou `D4` est libre ; avec un lien quand le document existe.
- **Les documents en ajout seul sont des archives datées** — journal des
  décisions, ADR acceptés, briefs clos, retours. Ce qu'ils disent vaut à leur
  date ; une règle en vigueur vit dans un document vivant, et l'archive y
  renvoie.
- **Quand on trouve un doublon**, on désigne le propriétaire, on supprime
  l'autre occurrence et on la remplace par un lien. On ne synchronise jamais deux
  copies.

La barrière de cohérence (`tools/coherence.py`) signale les doublons et les
liens cassés ; l'intégration continue la lance à chaque envoi.

## 2. Où ranger

| Ce qui concerne | Va dans |
|---|---|
| Le projet entier | `contexte/` |
| Un seul composant | le dossier du composant |
| Le retour d'exécution d'un brief | `retours/` |
| Un secret, un identifiant, une donnée personnelle | **jamais dans le dépôt** — §4 |
| Un fichier dont Git ne sait pas lire les différences (photo, PDF, modèle 3D, archive) | hors du dépôt, dans le **magasin** : le dossier `Projets-Frederic/Poulailler` du Google Drive de l'auteur, partagé avec qui en a besoin. Ses sous-dossiers sont dans [MAGASIN.md](MAGASIN.md) ; rien d'autre sans l'y ajouter. Les sources d'un fichier produit, quand elles sont du texte, entrent au dépôt |

Le plan du dépôt est dans le [README](../README.md). Le `.gitignore` refuse les
binaires en filet.

**On jette ce qui ne sert plus.** Un document dont l'objet a disparu se
supprime ; il ne s'archive pas. Git garde ce qu'il faut garder.

## 3. Qui fait quoi

| | Cowork | Claude Code | L'auteur |
|---|---|---|---|
| Rôle | Analyse, décisions, spécifications | Implémentation, tests, intégration continue | Arbitre ; matériel ; dépôts distants |
| Écrit | les `.md`, hors `retours/` | le code, les tests, les outils, la CI, `retours/` | — |
| Git | ses commits, **avant chaque travail confié à Claude Code** ; il ne pousse jamais | ses commits | pousse ; et tout ce qui touche au dépôt distant |

**La frontière est le type de fichier, pas la nature du contenu.** Un fichier
sans propriétaire n'est tenu par personne.

**L'exécutant d'un brief n'écrit rien dans `contexte/`** : ni le bilan ni la
clôture du brief, ni `REPRISE.md`, ni le journal. Ce qu'il voudrait y voir
changer va à son retour, dans « Questions laissées » ; Cowork coche la
clôture et écrit le bilan.

**Rien ne reste dans une conversation.** Cowork transmet par un **brief**
(`contexte/briefs/`, gabarit [brief](gabarits/brief.md)) ; l'exécutant répond par
un **retour** (`retours/NNNN-retour-sujet.md`, gabarit [retour](gabarits/retour.md)),
qui porte, pour chaque critère, la commande, l'instrument et la sortie. Un
résultat annoncé en conversation et absent du retour n'existe pas.

**Tout brief passe une relecture contradictoire avant de partir.** Une fois le
brief écrit, Cowork lance le contradicteur, un agent qui n'a pas vu sa
rédaction, avec la consigne [CONTRADICTEUR.md](CONTRADICTEUR.md). Le
contradicteur lit et ne modifie rien. Cowork traite chaque point — corrigé, ou
écarté avec sa raison —, le consigne dans la section « Relecture
contradictoire » du brief, et soumet à l'auteur ce qui relève de lui. Le brief
n'est commité, et confié, qu'ensuite.

**Une décision d'architecture** passe par un ADR ([gabarit](gabarits/adr.md)),
confronté à [INTENTION.md](INTENTION.md) et relu par le contradicteur avant
d'être accepté, puis consigné dans [DECISIONS.md](DECISIONS.md).

## 4. Sécurité et vie privée

**Aucun identifiant, aucun mot de passe, aucune clé, aucune adresse locale,
aucun SSID dans un fichier versionné** — ni en commentaire, ni à titre
d'exemple. Une adresse électronique d'exemple est en `example.org`.

**Aucune donnée sur une personne dans le dépôt** sans son accord : ni nom, ni
date, ni adresse. Le dépôt peut un jour devenir public.

Une configuration qui porte un secret ou une donnée personnelle vit hors de
l'arbre du dépôt ; seul son gabarit `.template` y est versionné, et le
`.gitignore` refuse le fichier réel en filet.

## 5. Commits

Format `type: sujet` — `feat`, `fix`, `refactor`, `docs`, `test`, `build`, `ci`,
`security`. Un commit, un changement cohérent. Citer l'identifiant quand il
existe : `fix: … (ADR-0001, D4)`.

## 6. Réflexes

- **Valider sur le réel.** Une compilation ne prouve rien sur une cible
  matérielle ; un test alimenté par des entrées inventées non plus.
- **Ne pas élargir le périmètre.** Un défaut trouvé en chemin se signale ; il ne
  se corrige pas dans la foulée.
- **Un commentaire n'est pas une preuve.** Vérifier le code ; en modifiant un
  bloc, corriger son commentaire.
- **En cas de doute sur un arbitrage, s'arrêter et demander.**

## 7. Développer module par module

**Un module se vérifie seul avant de rejoindre les autres.**

- **Un module se teste isolément** : il se compile et s'exécute sans les autres,
  sur l'hôte quand il est de logique pure, sur un banc minimal quand il touche
  au matériel. Ce dont il dépend lui est fourni par une interface, qu'un test
  remplace.
- **On n'agrège que ce dont le comportement est certain.** Un module rejoint
  l'ensemble quand ses tests passent et que son comportement réel a été
  constaté ; l'assemblage se vérifie ensuite pour lui-même, en ajoutant un
  module à la fois.
- **Un essai qui ne changerait aucune décision ne se fait pas.** Un essai part
  de la fonction du composant dans le projet, et de rien d'autre.
- **Une bonne couverture, sans excès.** On teste ce qui peut être faux sans se
  voir : les règles, les bornes, l'absence de mesure, les pannes et les reprises.
  On ne teste ni l'évidence, ni la bibliothèque d'un tiers, ni un détail
  d'implémentation qu'un remaniement légitime ferait échouer.

## 8. Un mot, un sens

**Le vocabulaire a un propriétaire : [GLOSSAIRE.md](GLOSSAIRE.md).**

- **Un terme du glossaire s'emploie dans son sens, et lui seul** — dans les
  documents, les briefs, les retours, les messages de commit et les échanges.
  Un mot que le glossaire écarte ne s'emploie pas.
- **Un terme nouveau, ou trouvé employé en deux sens, entre au glossaire dans le
  commit qui l'introduit ou le corrige.** Cowork le tient. Claude Code n'écrit
  pas le glossaire : il signale dans son retour, sous « Trouvé en chemin », un
  terme absent ou ambigu.
- **Le code garde ses identifiants anglais** ; quand ils diffèrent du mot
  français, le glossaire donne la correspondance.
- **En reprenant une session**, on lit le glossaire avec la méthode ; un écart
  trouvé dans un document vivant se corrige en place.
