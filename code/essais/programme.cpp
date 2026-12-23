// Le programme réel, tel qu'il est téléversé. L'IDE Arduino ajoute les
// déclarations des fonctions appelées avant d'être définies ; g++ non.
#include <Arduino.h>
#include <RTClib.h>

void arreterMoteur();
void chargerParametresEEPROM();
void gererAffichageLCD(DateTime maintenant);
void gererErreurs();
void afficherMessageErreur();
bool erreurEnCours();
void gererFermetureLumiere(int valeurLumiere, int heure, int minute);
void gererLEDErreur();
void gererMouvementPorte();
void verifierCapteurLuminosite();
void verifierRTC();
void verifierTension();

#include "../poulailler_automatique/poulailler_automatique.ino"
