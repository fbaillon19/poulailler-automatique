// L'Arduino et la porte simulés : ce qu'un essai règle et ce qu'il mesure.
#pragma once
#include <cstdint>
#include <set>
#include <string>
#include <utility>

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
extern int32_t positionEncodeur;   // 4 pas par cran ; un cran « + » la diminue
extern unsigned long ecritures;    // nombre de rtc.adjust()
void reglerDate(int annee, int mois, int jour, int heure, int minute);
void reparerHorloge();             // l'horloge figée repart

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

// Ce que la ligne 2 a montré moteur en marche : le texte, et vrai s'il montait
extern std::set<std::pair<std::string, bool>> vusEnMarche;

// Écran et LED
const int COLONNES = 16;
extern std::string ecran[2];       // les deux lignes affichées
extern bool ecranAllume;           // rétroéclairage
extern bool debordement;           // on a écrit au-delà de la 16e colonne
extern unsigned long effacements;  // nombre de clear()
extern unsigned long octetsEnMarche;  // octets envoyés à l'écran, moteur en marche
bool ledAllumee();

// Le capteur de courant et le moteur
extern bool capteurPresent;
extern bool capteurFou;            // courant et tension à 0x8000
extern int courantMa;              // moteur en marche ; négatif : monté à l'envers
extern int courantBlocageMa;       // au démarrage, et quand le moteur force
extern unsigned long dureeDemarrageMs;
extern bool forceSiBloque;         // force quand la porte est bloquée ou en haut
extern int tension12Mv;            // moteur en marche ; 0 : fil débranché
extern int tension12ReposMv;       // moteur arrêté

// Les vitesses de la porte de l'auteur, cm/s
extern double vitesseMontee;
extern double vitesseDescente;

// Le bus I2C
extern bool busCoince;             // chaque échange dure 3 ms et échoue
bool echange();                    // un échange sur le bus ; faux s'il échoue
extern int lecturesRatees;         // lectures de l'heure qui lâchent en route
uint32_t heureHorloge();           // l'heure de l'horloge, sans passer par le bus

void reglerHorloge(int annee, int heure, int minute);
void changerAnnee(int annee);          // garde l'heure du jour
void figerHorloge();                   // rtc.now() ne bouge plus
bool moteurEnMarche();

}  // namespace sim
