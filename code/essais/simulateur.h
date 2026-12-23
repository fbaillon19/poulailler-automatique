// L'Arduino et la porte simulés : ce qu'un essai règle et ce qu'il mesure.
#pragma once
#include <string>

namespace sim {

const unsigned long COURSE_MS = 8000;  // durée d'une course complète

// Réglages
extern int lumiere;                // 0..1023
extern int tensionMv;              // tension que readVcc() doit trouver
extern bool appui;                 // encodeur enfoncé
extern bool porteBloquee;
extern bool deuxFinsDeCourse;      // les deux contacts actifs en permanence
extern bool hautColle;             // contact haut actif quoi qu'il arrive
extern bool basColle;              // contact bas actif quoi qu'il arrive
extern bool horlogeAPerduLHeure;   // rtc.lostPower()

// Mesures
extern unsigned long positionMs;       // 0 = en bas, COURSE_MS = en haut
extern unsigned long msMoteur;         // temps moteur en marche
extern unsigned long msContreButee;    // dont : fin de course du sens déjà active

// Écran et LED
const int COLONNES = 16;
extern std::string ecran[2];       // les deux lignes affichées
extern bool ecranAllume;           // rétroéclairage
extern bool debordement;           // on a écrit au-delà de la 16e colonne
extern unsigned long effacements;  // nombre de clear()
bool ledAllumee();

void reglerHorloge(int annee, int heure, int minute);
void changerAnnee(int annee);          // garde l'heure du jour
void figerHorloge();                   // rtc.now() ne bouge plus
bool moteurEnMarche();

}  // namespace sim
