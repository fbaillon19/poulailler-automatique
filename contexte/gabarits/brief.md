# Brief NNNN — Titre

> **Exécutant** : *Claude Code · l'auteur, sur du matériel · l'auteur, sur le dépôt distant*
> **Décidé par** : *lien vers l'ADR ou l'entrée de DECISIONS*
> **Date** :

## Pourquoi ce lot

*Deux ou trois phrases, et le lien vers la décision. Ne pas la répéter.*

## Périmètre

*Parties nommées ; une partie = un commit cohérent.*

## Exclusions

*Ce qu'il ne faut pas faire, et pourquoi. Une exclusion sans raison sera
enfreinte de bonne foi.*

- **Rien dans `contexte/`**, ni bilan ni clôture — [METHODE](../METHODE.md) §3.

## Spécification

*Toute commande, expression ou configuration écrite ici a été exécutée avant
d'être écrite. Sinon : ⚠️ non vérifié, et la vérification attendue.*

## Critères d'acceptation

| # | Critère | Vérification |
|---|---|---|

*Une implémentation correcte peut-elle l'échouer ? Une implémentation qui ne fait
rien peut-elle le satisfaire ? Au moins un critère doit prouver quelque chose.*

## Point d'arrêt

*Optionnel : où s'arrêter pour rendre des chiffres avant de continuer.*

## Relecture contradictoire

*Écrite par Cowork après le passage du contradicteur — [METHODE](../METHODE.md)
§3 : le verdict, puis chaque point, corrigé ou écarté avec sa raison.*

## Clôture

- [ ] Le retour est commité dans `retours/`
- [ ] Le statut de l'ADR et `contexte/REPRISE.md` sont à jour
- [ ] La barrière passe sur le `HEAD` commité
- [ ] Les termes nouveaux ou corrigés sont au [glossaire](../GLOSSAIRE.md)

## Bilan

*Écrit par Cowork à la clôture, à partir du retour.*
