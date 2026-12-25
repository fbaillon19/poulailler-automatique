# 📝 Changelog - Poulailler Automatique

Toutes les modifications notables de ce projet sont documentées dans ce fichier.

Le format est basé sur [Keep a Changelog](https://keepachangelog.com/fr/1.0.0/),
et ce projet adhère au [Versionnage Sémantique](https://semver.org/lang/fr/).

---

## [1.6.0] — 24 décembre 2026, pas encore téléversée

### 🎉 Ajouté
- **Capteur de courant INA226** : un moteur qui force s'arrête en moins d'une seconde
- **Écran** : courant et tension du moteur ; sens du mouvement, démarrage compris
- **Alertes** : capteur de courant absent, et 12 V trop bas moteur en marche

### 🐛 Corrigé
- **Programme arrêté pour toujours**, moteur compris, quand le bus de l'écran et de l'horloge se bloque

## [1.5.0] — du 13 janvier au 23 décembre 2026

### 🎉 Ajouté
- **Date et heure réglables au bouton** (23 décembre)
- **Heure d'été automatique** ; l'horloge garde l'heure d'hiver, et les années vont jusqu'à 2099 (23 décembre)

### 🔧 Modifié
- **La nuit** : une porte ouverte se ferme 10 min après son dernier mouvement, obstacle compris, jusqu'à l'heure d'ouverture (23 décembre)
- **Horloge en panne ou absente** : la lumière seule ferme encore la porte (23 décembre)
- **Démarrage la nuit, ou avec une horloge qui a perdu l'heure** : la porte se ferme et le reste (23 décembre)
- **Appui de 1,5 s** : sans effet tant qu'une erreur ou une alerte est affichée ; acquitter n'ouvre donc plus les réglages (23 décembre)
- **Écran pendant une alerte** : son nom sur la première ligne, l'état de la porte sur la seconde ; il s'éteint après 30 s (23 décembre)
- **Alertes** : elles ne suspendent plus l'automatique ; avec une alerte de lumière, la porte se ferme à l'heure maximum (23 décembre)

### 🗑️ Supprimé
- **`test_complete`**, croquis d'essai écrit pour l'ancien bouton (23 décembre)

### 🔧 Construction
- **Avertissements du compilateur** : corrigés, et désormais bloquants (23 décembre)
- **PlatformIO** remplace l'IDE Arduino, qui reste utilisable ; bibliothèques et compilateur figés, programme inchangé (23 décembre)

### 🐛 Corrigé
- **Porte crue fermée** quand la fin de course basse reste collée : c'est une erreur, qui s'efface seule si le contact se libère (23 décembre)
- **Porte qui remonte** après un obstacle, la corde s'enroulant à l'envers : elle est reprise avant chaque nouvel essai (23 décembre)
- **Ouverture bloquée** le matin : la porte se ferme quand même le soir (23 décembre)
- **Obstacle caché le soir** par `Ferme dans … mn` (23 décembre)
- **Nombre énorme affiché** à la fin de la temporisation (23 décembre)
- **Porte crue fermée après l'acquittement d'une erreur** : les fins de course sont relues, et la vérification du démarrage relancée au besoin (23 décembre)
- **Moteur sans surveillance** pendant les réglages, une erreur ou une alerte (23 décembre)
- **Erreur masquée par une alerte** : la plus grave reste affichée (23 décembre)
- **Horloge déclarée figée à tort** : comparaison de la date complète, et non de l'heure (13 janvier)
- **Capteur de lumière déclaré hors service la nuit** : un seul test par jour, à 13 h, confirmé une minute après (14 et 19 janvier)
- **Fins de course déclarées incohérentes à tort** : vérification avant chaque mouvement, répétée après 3 s (9 février)
- **Acquittement d'une erreur** : il relance le mode automatique (9 février)

---

## [1.4.0] - 2026-01-07 ⭐ **VERSION PRODUCTION**

### 🎉 Ajouté - Retours terrain intégrés
- **Heure minimum fermeture paramétrable** (15h-17h) : Ne jamais fermer avant cette heure
  - Évite fermeture immédiate en hiver après ouverture (7h = nuit)
  - Mode réglage heure + minutes
- **Temporisation fermeture paramétrable** (10-30 minutes) : Délai anti-nuages configurable
- **Affichage luminosité temps réel** : Alterne avec heure toutes les 3s sur LCD
- **Calibration automatique au démarrage** : Fermeture complète puis ouverture
  - Vérification capteurs fin de course
  - Détection erreurs dès le démarrage
- **Gestion d'erreurs complète** :
  - Détection capteurs fin de course incohérents (2 activés)
  - Détection capteur fin de course HS (timeout sans déclenchement)
  - Détection RTC aberrant (année invalide 2025-2030)
  - Détection RTC figé (heure ne progresse pas)
  - Détection capteur luminosité HS (valeurs 0 ou 1023 constantes)
  - Détection tension alimentation faible (< 4.5V)
- **LED clignotement différencié** :
  - 200ms = Erreur critique (arrêt automatique)
  - 1s = Alerte (fonctionnement dégradé)
  - 500ms = Coupure RTC (pile à changer)
- **Acquittement erreurs** : Appui TRÈS long 5s pour reset
- **10 modes de réglage** au total (contre 5 en v1.3.0)

### 🔧 Modifié - Interface améliorée
- **Appui long réduit à 1.5s** (au lieu de 3s) pour entrer en mode réglage
- **Navigation par appui BREF** entre modes (au lieu d'appui long) - Plus pratique !
- **Seuil par défaut 100** (au lieu de 300) - Validé sur terrain (utilisateur à 30)
- **Messages LCD plus explicites** : Type d'erreur clairement affiché
- **Structure EEPROM réorganisée** : Nouvelles adresses pour tous paramètres

### 🐛 Corrigé
- **Erreur RTC figé faux positif** : Ajout flag initialisation, vérification après 4 min
- **Clignotement désagréable heures** : Nombre caractères identique ON/OFF
- **Logique fermeture** : Vérification heure minimum avant fermeture automatique

### 📚 Documentation
- Ajout README détaillé v1.4.0
- Mise à jour README.md principal
- Guide gestion d'erreurs
- Messages Serial détaillés pour debug

### 🧪 Validation terrain
- **Testé plusieurs jours** en conditions réelles
- **Calibration démarrage** : Validée (détection capteur coincé par froid)
- **Heure minimum fermeture** : Validée (pas de fermeture immédiate hiver)
- **Seuil luminosité** : Ajusté terrain (100 par défaut, utilisateur à 30)
- **Interface encodeur** : Navigation fluide et intuitive

---

## [1.3.0] - 2025-12-26

### 🎉 Ajouté
- **Encodeur rotatif KY-040** : Interface professionnelle et intuitive
- **Bibliothèque Encoder** : Utilisation de la bibliothèque de Paul Stoffregen (ultra-fiable)
- **Rotation pour modifier valeurs** : Tourner CW/CCW pour incrémenter/décrémenter (±1 par cran)
- **Architecture procédurale** : Code simplifié sans POO
- **Condensateurs 100nF** : Recommandation pour filtrage encodeur (CLK-GND, DT-GND)
- **Messages Serial détaillés** : Debug complet avec indication direction rotation

### 🔧 Modifié
- **Click bref** : Ouvrir/fermer porte (ou rallumer LCD)
- **Click long** : Navigation modes réglage (3 secondes)
- **Suppression double-click** : Remplacé par rotation encodeur
- **Pins utilisées** : CLK=D2, DT=D4, SW=D5
- **Timeout réglage** : 30s (au lieu de 60s) avec extinction LCD
- **Rafraîchissement LCD** : Throttlé à 200ms pour éviter blocages

### 🐛 Corrigé
- **Bug double-click** : Supprimé complètement (remplacé par rotation)
- **Blocages LCD** : Plus de problèmes de timing avec OneButton
- **Direction rotation** : Sens horaire (CW) incrémente correctement
- **Déclarations forward** : Ajout prototypes fonctions pour compilation

### 🗑️ Supprimé
- **Bibliothèque OneButton** : Plus nécessaire
- **Gestion manuelle interruptions** : Déléguée à bibliothèque Encoder
- **Code complexe timing bouton** : Simplifié grâce à Encoder

### 📚 Documentation
- Ajout README_v1.3.0.md avec guide encodeur KY-040
- Mise à jour README.md principal
- Section troubleshooting encodeur rotatif

---

## [1.2.0] - 2025-12-25

### 🎉 Ajouté
- **Architecture modulaire** : Séparation en fichiers `button.h` et `button.cpp`
- **Bibliothèque OneButton** : Gestion professionnelle des événements bouton
- **Messages debug Serial** : Traces détaillées pour chaque action
- **Documentation v1.2.0** : Guide d'installation et utilisation OneButton
- **Rallumage automatique LCD** : Lors de chaque transition de mode
- **Définitions enum explicites** : Valeurs 0-5 pour éviter ambiguïtés

### 🔧 Modifié
- **Gestion du bouton** : Passage de code manuel à OneButton (callbacks)
- **Structure du code** : 1 fichier monolithique → 3 fichiers modulaires
- **Timing bouton** : 
  - Appui long : 3000ms
  - Clic : 250ms max
  - Double-clic : 500ms entre clics
- **Fonction `gererAffichageLCD()`** : Scope local avec accolades dans `case MODE_REGLAGE_SEUIL`

### 🐛 Corrigé
- **Bug affichage modes timeout** : L'enum n'était pas visible dans tous les fichiers
  - Solution : Définition explicite dans `button.h` avec valeurs `= 0, = 1...`
- **LCD ne s'affichait pas** : Problème de scope dans switch/case
  - Solution : Ajout d'accolades `{}` autour des case avec variables locales
- **LCD s'éteignait en mode réglage** : Timeout inactivité se déclenchait
  - Solution : Appel `allumerLCD()` à chaque transition de mode
- **Méthode OneButton** : `setIdleTicks()` n'existe pas
  - Solution : Utilisation de `setIdleMs()` à la place

### 📚 Documentation
- Ajout README_v1.2.0.md avec guide OneButton
- Mise à jour README.md principal
- Ajout section troubleshooting compilation

### 🔍 Débogage amélioré
- Messages Serial pour chaque événement bouton
- Affichage mode actuel lors des transitions
- Logs détaillés des actions utilisateur

---

## [1.1.0] - 2025-12-24

### 🎉 Ajouté
- **Gestion rétroéclairage LCD** : Extinction automatique après 30s d'inactivité
- **Réveil automatique LCD** : Toutes les minutes pendant temporisation fermeture
- **Double-clic** : Éteindre manuellement le LCD
- **Variable `derniereActivite`** : Tracking inactivité utilisateur
- **Constante `TIMEOUT_LCD`** : 30 secondes configurable

### 🔧 Modifié
- **Gestion bouton** : Ajout détection double-clic (500ms)
- **Fonction `allumerLCD()`** : Met à jour `derniereActivite`
- **Loop principale** : Logique extinction automatique LCD

### 🐛 Corrigé
- **LCD restait allumé** : Ajout timeout inactivité
- **Pas de réveil pendant temporisation** : Timer 1 minute ajouté
- **Consommation énergie** : LCD s'éteint la nuit

---

## [1.0.0] - 2025-12-20

### 🎉 Version initiale
- **Ouverture automatique** à 7h00
- **Fermeture luminosité** avec temporisation 10 minutes anti-nuages
- **Fermeture forcée** à 23h00
- **Interface LCD 16x2** : Affichage heure + statut
- **Bouton multifonction** :
  - Appui bref : Ouvrir/fermer manuellement
  - Appui long : Accès réglages
- **Système anti-obstacle** : Timeout moteur configurable
- **Sauvegarde EEPROM** : Seuil luminosité, timeouts
- **LED alerte** : Clignotement si coupure courant RTC
- **Capteurs fin de course** : Haut et bas
- **Modes de réglage** :
  - Heure
  - Minutes
  - Seuil luminosité
  - Timeout ouverture
  - Timeout fermeture
- **RTC DS3231** : Horloge temps réel précise
- **Gestion I2C** : LCD + RTC sur même bus
- **Documentation complète** : 
  - Guide câblage
  - Liste composants
  - Guide montage mécanique
  - Schémas Fritzing

---

## Types de changements

- `Ajouté` : Nouvelles fonctionnalités
- `Modifié` : Changements de fonctionnalités existantes
- `Obsolète` : Fonctionnalités bientôt retirées
- `Supprimé` : Fonctionnalités retirées
- `Corrigé` : Corrections de bugs
- `Sécurité` : Corrections de vulnérabilités

---

**[1.4.0]** : https://github.com/fbaillon19/poulailler-automatique/releases/tag/v1.4.0  
**[1.3.0]** : https://github.com/fbaillon19/poulailler-automatique/releases/tag/v1.3.0  
**[1.2.0]** : https://github.com/fbaillon19/poulailler-automatique/releases/tag/v1.2.0  
**[1.1.0]** : https://github.com/fbaillon19/poulailler-automatique/releases/tag/v1.1.0  
**[1.0.0]** : https://github.com/fbaillon19/poulailler-automatique/releases/tag/v1.0.0
