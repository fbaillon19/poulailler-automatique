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
void lancerMoteur(bool monter);
void lancerOuverture();
void lancerFermeture();
void attendreFinMouvement();
bool verifierBasse();
void redescendreEtSignaler(unsigned long montee);
void leverErreurFinDeCourse();
void surveillerPosition();
void relireBas();
void gererNuitSansHorloge();
bool porteEnMouvement();
void suivreOuvertureDue(DateTime maintenant);
void noterDepart();
void lancerDescente();
void arreterSurObstacle(bool force);
void abandonnerFermeture(bool force);
bool lireCapteur(uint8_t registre, uint16_t &valeur);
bool configurerCapteur();
void preparerMesure();
void mesurerMoteur();
bool moteurForce();
void publierReleve();
void afficherMouvement();
void afficherReleve();
bool porteRemonte();
void gererRemontee();
bool heureEte(const DateTime &hiver);
DateTime heureLocale();
DateTime lireHorloge();
bool ecranSuspendu();
int longueurMois(int mois, int annee);
int jourRegle();
int enBoucle(int valeur, int direction, int nombre);
DateTime heureHiver(const DateTime &locale);
void afficherChamp(int valeur, bool cache);
void afficherReglageDate();
void entrerReglagesDate();
void terminerReglagesDate();
void ouvrirPorte();

#include "../poulailler_automatique/poulailler_automatique.ino"
