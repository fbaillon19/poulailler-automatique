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
extern bool horlogeAbsente;        // rtc.begin() échoue
extern bool hautMuet;              // contact haut jamais actif
extern bool basMuet;               // contact bas jamais actif

// La porte de l'auteur (brief 0005) : course de 50 cm, 3 s en descente et 4 s en
// montée, 80 cm de corde sur un tambour, et 5 % de redescente une fois en haut.
// Sans porteAuteur : la porte de 8 s, sans corde. porteBloquee la coince.
const double HAUT_CM = 50;
extern bool porteAuteur;
extern double obstacleCm;          // la porte ne descend pas dessous ; 0 : rien
void placerPorte(double cm);
double hauteurCm();
extern double hauteurMaxCm;        // la plus haute atteinte, à remettre à zéro
extern unsigned long msMonteeEnDescente;  // la porte monte, le moteur descendant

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
