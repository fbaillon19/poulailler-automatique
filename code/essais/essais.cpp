// Les essais, un par critère des briefs 0001 (E1 à E16) et
// 0002 (A1 à A15), 0004 (S1 à S13) et 0005 (P1 à P26)
// et 0006 (H0 à H16) et 0007 (M1 à M14).
//   essais            lance tous les cas, chacun dans un processus neuf
//   essais <numéro>   lance un seul cas
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <unistd.h>

#include <EEPROM.h>
#include <RTClib.h>

#include "bascules.h"
#include "rotary_encoder.h"
#include "simulateur.h"

// Le programme
void setup();
void loop();
extern uint8_t erreurActuelle;
DateTime heureLocale();
extern bool horlogeAbsente;
extern int regleJour, regleMois, regleAnnee, regleHeure, regleMinute;

namespace {

const uint8_t AUCUNE = 0, CAPTEURS_INCOHERENTS = 1, FIN_COURSE_HS = 2;
const uint8_t RTC_ABERRANT = 3, RTC_FIGE = 4;
const uint8_t ALERTE_LUMIERE = 10, ALERTE_TENSION = 11, ALERTE_COURANT = 12;
const unsigned long TOLERANCE_BUTEE_MS = 100;

std::string constats;  // ce qui a échoué dans le cas en cours

uint32_t heureSimulee() { return sim::heureHorloge(); }

std::string etat() {
  const DateTime t(sim::heureHorloge());
  char texte[200];
  std::snprintf(texte, sizeof texte,
                "%02d:%02d:%02d position=%lu/%lu porteOuverte=%d moteur=%d "
                "etat=%d erreur=%d contreButee=%.2fs",
                t.hour(), t.minute(), t.second(), sim::positionMs, sim::COURSE_MS,
                porteOuverte, sim::moteurEnMarche(), etatActuel, erreurActuelle,
                sim::msContreButee / 1000.0);
  if (sim::porteAuteur) {
    std::snprintf(texte, sizeof texte,
                  "%02d:%02d:%02d hauteur=%.1fcm porteOuverte=%d moteur=%d etat=%d erreur=%d",
                  t.hour(), t.minute(), t.second(), sim::hauteurCm(), porteOuverte,
                  sim::moteurEnMarche(), etatActuel, erreurActuelle);
  }
  return texte;
}

bool verifie(bool condition, const std::string &attendu) {
  if (!condition) {
    constats += "        attendu : " + attendu + "\n        constaté : " + etat() + "\n";
  }
  return condition;
}

void fermee(const std::string &quand) {
  verifie(sim::positionMs == 0 && !porteOuverte && !sim::moteurEnMarche(),
          "porte fermée " + quand);
}

void ouverte(const std::string &quand) {
  verifie(sim::positionMs == sim::COURSE_MS && porteOuverte && !sim::moteurEnMarche(),
          "porte ouverte " + quand);
}

void sansButee() {
  verifie(sim::msContreButee <= TOLERANCE_BUTEE_MS, "au plus 0,1 s contre la butée");
}

// Mise sous tension ; les mesures partent de la fin de setup().
void demarrer(int heure, int minute, int annee = 2026) {
  sim::reglerHorloge(annee, heure, minute);
  setup();
  sim::msMoteur = 0;
  sim::msContreButee = 0;
}

void tourner(unsigned long ms) {
  const unsigned long fin = millis() + ms;
  while (millis() < fin) loop();
}

// Avance jusqu'à la prochaine fois que l'horloge marque heure:minute:00.
// Avec « erreurGardee », vérifie ce code après chaque passage dans loop().
void jusqua(int heure, int minute, int erreurGardee = -1, int seconde = 0) {
  const uint32_t cible = heure * 3600UL + minute * 60UL + seconde;
  const uint32_t fin = heureSimulee() + (cible + 86400 - heureSimulee() % 86400) % 86400;
  bool gardee = true;
  while (heureSimulee() < fin) {
    loop();
    if (gardee && erreurGardee >= 0 && erreurActuelle != erreurGardee) {
      gardee = verifie(false, "erreurActuelle = " + std::to_string(erreurGardee) +
                                  " à chaque passage dans loop()");
    }
  }
}

void appuyer(unsigned long ms) {
  sim::appui = true;
  tourner(ms);
  sim::appui = false;
  tourner(100);
}

void appuiBref() { appuyer(100); }

// Écran éteint, un appui ne fait que le rallumer.
void allumerEcran() {
  if (!lcdAllume) appuiBref();
}

void attendreErreur(uint8_t code, unsigned long maximumMs) {
  const unsigned long fin = millis() + maximumMs;
  while (erreurActuelle != code && millis() < fin) loop();
  verifie(erreurActuelle == code, "erreurActuelle = " + std::to_string(code));
}

void heureMaximum(int heure, int minute) {
  EEPROM.write(4, heure);
  EEPROM.write(5, minute);
}

// --------------------------------------------------------------------------

void e1() {
  demarrer(12, 0);
  jusqua(15, 0);
  sim::lumiere = 5;
  jusqua(16, 5);
  ouverte("à 16 h 05");
  jusqua(16, 12);
  fermee("à 16 h 12");
  jusqua(6, 30);
  sim::lumiere = 800;
  jusqua(7, 1);
  ouverte("le lendemain à 7 h 01");
}

void e2() {
  demarrer(12, 0);
  allumerEcran();
  appuiBref();
  verifie(etatActuel == FERMETURE, "fermeture lancée");
  appuyer(1600);
  verifie(modeActuel != MODE_NORMAL, "dans les réglages");
  tourner(20000);
  fermee("20 s après");
  sansButee();
}

void e3() {
  demarrer(12, 0);
  sim::tensionMv = 4000;
  attendreErreur(ALERTE_TENSION, 70000);
  allumerEcran();
  appuiBref();
  tourner(60000);
  fermee("60 s après");
  sansButee();
}

void e4() {
  demarrer(12, 0);
  while (millis() < 57000) loop();  // la tension est relue après 60 s
  allumerEcran();
  appuiBref();
  verifie(etatActuel == FERMETURE && erreurActuelle == AUCUNE, "fermeture lancée sans alerte");
  sim::tensionMv = 4000;
  attendreErreur(ALERTE_TENSION, 6000);
  verifie(etatActuel == FERMETURE, "alerte survenue pendant la fermeture");
  tourner(60000);
  fermee("60 s après");
  sansButee();
}

void e5() {
  demarrer(12, 0);
  sim::tensionMv = 4000;
  attendreErreur(ALERTE_TENSION, 70000);
  sim::porteBloquee = true;
  allumerEcran();
  appuiBref();
  verifie(etatActuel == FERMETURE, "fermeture lancée");
  tourner(29000);
  verifie(sim::moteurEnMarche(), "moteur encore en marche avant le délai maximal");
  tourner(2000);
  verifie(!sim::moteurEnMarche(), "moteur arrêté au délai maximal");
  verifie(etatActuel == ERREUR_OBSTACLE, "état ERREUR_OBSTACLE");
}

void e6() {
  demarrer(2, 0);
  fermee("à la fin de setup()");
  jusqua(6, 59);
  fermee("à 6 h 59");
  jusqua(7, 2);
  ouverte("à 7 h 02");
}

void e7() {
  demarrer(23, 10);
  fermee("à la fin de setup()");
}

void e8_matin() {
  demarrer(6, 59);
  jusqua(7, 2);
  ouverte("à 7 h 02");
}

void e8_midi() {
  demarrer(12, 0);
  ouverte("à la fin de setup()");
}

void e8_soir() {
  demarrer(20, 0);
  ouverte("à la fin de setup()");
}

void e9_tout() {
  sim::horlogeAPerduLHeure = true;
  demarrer(0, 0, 2000);
  fermee("à la fin de setup()");
  verifie(erreurActuelle == AUCUNE, "aucune erreur levée par setup()");
  loop();
  verifie(erreurActuelle == RTC_ABERRANT, "puis ERREUR_RTC_ABERRANT");
  jusqua(7, 2);
  fermee("à 7 h 02");
  allumerEcran();
  appuiBref();
  tourner(20000);
  ouverte("après un appui bref");
  sansButee();
}

void e9_annee() {
  demarrer(12, 0, 2000);
  fermee("à la fin de setup()");
  verifie(erreurActuelle == AUCUNE, "aucune erreur levée par setup()");
}

void e9_perte() {
  sim::horlogeAPerduLHeure = true;
  demarrer(12, 0);
  fermee("à la fin de setup()");
  verifie(erreurActuelle == AUCUNE, "aucune erreur levée par setup()");
  jusqua(7, 2);
  ouverte("le lendemain à 7 h 02");
}

void e10() {
  demarrer(12, 0);
  sim::tensionMv = 4000;
  attendreErreur(ALERTE_TENSION, 70000);
  jusqua(17, 0);
  sim::lumiere = 0;
  jusqua(17, 20);
  fermee("à 17 h 20");
}

void e11() {
  demarrer(12, 0);
  jusqua(12, 30);
  sim::lumiere = 0;
  jusqua(13, 2);
  verifie(erreurActuelle == ALERTE_LUMIERE, "alerte de lumière à 13 h 02");
  jusqua(16, 20);
  ouverte("à 16 h 20");
  jusqua(23, 2);
  fermee("à 23 h 02");
}

void e12() {
  demarrer(12, 0);
  jusqua(12, 30);
  sim::lumiere = 0;
  jusqua(13, 2);
  verifie(erreurActuelle == ALERTE_LUMIERE, "alerte de lumière à 13 h 02");
  sim::tensionMv = 4000;
  jusqua(16, 20, ALERTE_LUMIERE);
  ouverte("à 16 h 20");
  jusqua(23, 2, ALERTE_LUMIERE);
  fermee("à 23 h 02");
}

void e13() {
  demarrer(12, 0);
  jusqua(12, 0, -1, 30);
  sim::changerAnnee(2000);
  loop();
  verifie(erreurActuelle == RTC_ABERRANT, "ERREUR_RTC_ABERRANT");
  sim::tensionMv = 4000;
  sim::msMoteur = 0;
  jusqua(23, 2, RTC_ABERRANT);
  verifie(sim::msMoteur == 0, "rien ne bouge à 23 h");
}

void e14() {
  demarrer(12, 0);
  sim::tensionMv = 4000;
  jusqua(12, 2);
  verifie(erreurActuelle == ALERTE_TENSION, "alerte de tension à 12 h 01");
  jusqua(12, 30);
  sim::lumiere = 0;
  jusqua(13, 2);
  verifie(erreurActuelle == ALERTE_LUMIERE, "alerte de lumière à 13 h 02");
  jusqua(16, 20);
  ouverte("à 16 h 20");
  jusqua(23, 2);
  fermee("à 23 h 02");
}

void e15() {
  sim::deuxFinsDeCourse = true;
  demarrer(12, 0);
  verifie(erreurActuelle == CAPTEURS_INCOHERENTS, "ERREUR_CAPTEURS_INCOHERENTS au démarrage");
  sim::tensionMv = 4000;
  sim::lumiere = 0;
  jusqua(13, 3, CAPTEURS_INCOHERENTS);
}

void e16_apres_minuit_12h() {
  heureMaximum(0, 30);
  demarrer(12, 0);
  ouverte("à la fin de setup()");
}

void e16_apres_minuit_23h() {
  heureMaximum(0, 30);
  demarrer(23, 0);
  ouverte("à la fin de setup()");
}

void e16_apres_minuit_2h() {
  heureMaximum(0, 30);
  demarrer(2, 0);
  fermee("à la fin de setup()");
  jusqua(6, 59);
  fermee("à 6 h 59");
}

void e16_egale_ouverture() {
  heureMaximum(7, 0);
  demarrer(2, 0);
  ouverte("à la fin de setup()");
}

// --- Brief 0002 -----------------------------------------------------------

// Appui de 5,5 s, écran allumé. Rend l'instant du passage des 5 s.
unsigned long acquitter() {
  allumerEcran();
  const unsigned long cinqSecondes = millis() + 5000;
  appuyer(5500);
  return cinqSecondes;
}

// Jusqu'à « delai » après l'instant donné.
void tournerDepuis(unsigned long instant, unsigned long delai) {
  while (millis() < instant + delai) loop();
}

void sansReglages() { verifie(modeActuel == MODE_NORMAL, "pas de réglages"); }
void aucunCode() { verifie(erreurActuelle == AUCUNE, "aucun code"); }
void moteurJamaisLance() { verifie(sim::msMoteur == 0, "moteur jamais lancé"); }

// Deux fins de course actives au démarrage, porte en haut : la basse est collée.
void demarrerBasseCollee(int heure) {
  sim::positionMs = sim::COURSE_MS;
  sim::basColle = true;
  demarrer(heure, 0);
  verifie(erreurActuelle == CAPTEURS_INCOHERENTS, "ERREUR_CAPTEURS_INCOHERENTS");
}

void repareeEtOuverte() {
  aucunCode();
  sansReglages();
  moteurJamaisLance();
  verifie(porteOuverte, "porteOuverte vrai");
  jusqua(17, 0);
  sim::lumiere = 0;
  jusqua(17, 20);
  fermee("à 17 h 20");
}

void a1() {
  demarrerBasseCollee(12);
  sim::basColle = false;
  acquitter();
  repareeEtOuverte();
}

void a2() {
  sim::positionMs = 0;
  sim::hautColle = true;
  demarrer(12, 0);
  verifie(erreurActuelle == CAPTEURS_INCOHERENTS, "ERREUR_CAPTEURS_INCOHERENTS");
  sim::hautColle = false;
  tournerDepuis(acquitter(), 25000);
  ouverte("25 s après");
  sansReglages();
  aucunCode();
}

void a3() {
  sim::deuxFinsDeCourse = true;
  demarrer(12, 0);
  const unsigned long t = acquitter();
  tournerDepuis(t, 2000);
  verifie(erreurActuelle == CAPTEURS_INCOHERENTS, "ERREUR_CAPTEURS_INCOHERENTS");
  moteurJamaisLance();
  sansReglages();
}

// Porte bloquée à mi-course dès la mise sous tension.
void demarrerBloquee(int heure) {
  sim::porteBloquee = true;
  demarrer(heure, 0);
  verifie(erreurActuelle == FIN_COURSE_HS, "ERREUR_CAPTEUR_FIN_COURSE_HS");
}

void a4() {
  demarrerBloquee(12);
  sim::porteBloquee = false;
  tournerDepuis(acquitter(), 20000);
  ouverte("20 s après");
  aucunCode();
}

void a5() {
  demarrerBloquee(2);
  sim::porteBloquee = false;
  tournerDepuis(acquitter(), 20000);
  fermee("20 s après");
  jusqua(6, 59);
  fermee("à 6 h 59");
  jusqua(7, 2);
  ouverte("à 7 h 02");
}

void a6() {
  demarrerBloquee(12);
  tournerDepuis(acquitter(), 80000);
  verifie(sim::msMoteur >= 75000 && sim::msMoteur <= 75100,
          "moteur en marche 75 s, remontée comprise (constaté " + std::to_string(sim::msMoteur) + " ms)");
  verifie(erreurActuelle == FIN_COURSE_HS, "ERREUR_CAPTEUR_FIN_COURSE_HS");
  verifie(!sim::moteurEnMarche(), "moteur arrêté");
  verifie(!modeAutomatiqueActif, "modeAutomatiqueActif faux");
}

void a7() {
  demarrer(12, 0);
  sim::tensionMv = 4000;
  attendreErreur(ALERTE_TENSION, 70000);
  sim::tensionMv = 5000;
  allumerEcran();
  appuyer(3000);
  sansReglages();
  verifie(erreurActuelle == ALERTE_TENSION, "l'alerte reste");
  acquitter();
  aucunCode();
  sansReglages();
  moteurJamaisLance();
}

// Fermeture manuelle arrêtée à mi-course par un obstacle.
void obstacleAMiCourse() {
  allumerEcran();
  appuiBref();
  tourner(4000);
  sim::porteBloquee = true;
  tourner(30000);
  verifie(etatActuel == ERREUR_OBSTACLE && sim::positionMs > 0 && sim::positionMs < sim::COURSE_MS,
          "porte arrêtée à mi-course par un obstacle");
}

void a8() {
  demarrer(12, 0);
  obstacleAMiCourse();
  sim::tensionMv = 4000;
  attendreErreur(ALERTE_TENSION, 70000);
  sim::tensionMv = 5000;
  sim::msMoteur = 0;
  acquitter();
  aucunCode();
  moteurJamaisLance();
  verifie(etatActuel == ERREUR_OBSTACLE, "etatActuel vaut encore ERREUR_OBSTACLE");
}

void a9() {
  sim::deuxFinsDeCourse = true;
  demarrer(12, 0);
  allumerEcran();
  appuyer(3000);
  sansReglages();
  verifie(erreurActuelle == CAPTEURS_INCOHERENTS, "l'erreur reste");
}

void a10() {
  demarrer(12, 0);
  allumerEcran();
  appuiBref();
  sim::changerAnnee(2000);
  loop();
  verifie(erreurActuelle == RTC_ABERRANT && sim::moteurEnMarche(),
          "erreur d'horloge, moteur en marche");
  sim::changerAnnee(2026);
  const unsigned long t = acquitter();
  verifie(sim::moteurEnMarche(), "acquittée avant la fin de la course");
  tournerDepuis(t, 20000);
  fermee("20 s après");
  sansReglages();
}

void a11() {
  demarrerBasseCollee(12);
  sim::changerAnnee(2000);
  loop();
  verifie(erreurActuelle == CAPTEURS_INCOHERENTS, "l'erreur de fins de course garde la place");
  sim::changerAnnee(2026);
  sim::basColle = false;
  acquitter();
  repareeEtOuverte();
}

void a12() {
  demarrerBasseCollee(2);
  sim::basColle = false;
  tournerDepuis(acquitter(), 20000);
  fermee("20 s après");
  jusqua(6, 59);
  fermee("à 6 h 59");
  jusqua(7, 2);
  ouverte("à 7 h 02");
}

// L'horloge reste figée après l'acquittement.
void a13() {
  demarrer(12, 0);
  obstacleAMiCourse();
  sim::figerHorloge();
  attendreErreur(RTC_FIGE, 300000);
  sim::porteBloquee = false;
  tournerDepuis(acquitter(), 20000);
  fermee("20 s après");
  tourner(600000);
  fermee("10 min plus tard");
}

void a14() {
  demarrer(12, 0);
  allumerEcran();
  appuyer(1600);
  verifie(modeActuel != MODE_NORMAL, "dans les réglages");
  sim::changerAnnee(2000);
  loop();
  verifie(erreurActuelle == RTC_ABERRANT, "erreur d'horloge");
  sim::changerAnnee(2026);
  acquitter();
  aucunCode();
  sansReglages();
  moteurJamaisLance();
}

void a15() {
  demarrer(12, 0);
  allumerEcran();
  appuyer(1600);
  verifie(modeActuel == MODE_REGLAGE_HEURE_OUVERTURE, "réglages ouverts");
}

// --- Brief 0004 -----------------------------------------------------------

std::string complete(const std::string &texte) {
  return texte + std::string(sim::COLONNES - texte.size(), ' ');
}

std::string vu(int ligne) { return "« " + sim::ecran[ligne] + " »"; }

void affiche(int ligne, const std::string &texte) {
  verifie(sim::ecran[ligne] == complete(texte),
          "ligne " + std::to_string(ligne + 1) + " « " + complete(texte) + " » (vu " + vu(ligne) + ")");
}

// La ligne 1 sans code : l'heure ou la luminosité, sur ses 16 caractères.
bool estHeure() {
  const std::string &l = sim::ecran[0];
  return l[2] == ':' && l.substr(5) == std::string(11, ' ');
}
bool estLumiere() {
  const std::string &l = sim::ecran[0];
  return l.substr(0, 4) == "Lum:" && l.substr(8) == std::string(8, ' ');
}

bool estMoteur() { return sim::ecran[0].substr(0, 4) == "Mot:"; }

// Attend le tour du relevé en ligne 1.
void ligneMoteur(const std::string &texte) {
  allumerEcran();
  for (int i = 0; i < 120 && !estMoteur(); ++i) tourner(100);
  affiche(0, texte);
}

void allume() { verifie(sim::ecranAllume, "écran allumé"); }
void eteint() { verifie(!sim::ecranAllume, "écran éteint"); }

// 4,3 V jusqu'à l'alerte, puis 5 V ; écran allumé ensuite.
void alerteTension() {
  sim::tensionMv = 4300;
  attendreErreur(ALERTE_TENSION, 70000);
  sim::tensionMv = 5000;
  allumerEcran();
  tourner(500);
}

void alerteLumiere() {
  jusqua(12, 30);
  sim::lumiere = 0;
  jusqua(13, 2);
  verifie(erreurActuelle == ALERTE_LUMIERE, "alerte de lumière");
}

void s1() {
  demarrer(12, 0);
  alerteTension();
  affiche(0, "ALERTE TENSION");
  affiche(1, "Porte ouverte");
  tourner(31000);
  eteint();
  int changements = 0;
  bool led = sim::ledAllumee();
  const unsigned long fin = millis() + 10000;
  while (millis() < fin) {
    loop();
    if (sim::ledAllumee() != led) {
      led = sim::ledAllumee();
      ++changements;
    }
  }
  verifie(changements >= 9 && changements <= 11,
          "LED : 9 à 11 changements en 10 s (vu " + std::to_string(changements) + ")");
}

void s2() {
  demarrer(12, 0);
  alerteLumiere();
  allumerEcran();
  tourner(500);
  affiche(0, "ALERTE LUMIERE");
  affiche(1, "Porte ouverte");
}

void s3() {
  demarrer(12, 0);
  alerteTension();
  jusqua(17, 0);
  sim::lumiere = 0;
  jusqua(17, 5);
  allume();
  verifie(sim::ecran[1].rfind("Ferme dans ", 0) == 0, "ligne 2 « Ferme dans » (vu " + vu(1) + ")");
  affiche(0, "ALERTE TENSION");
  jusqua(17, 10, -1, 12);
  affiche(1, "Porte fermee");
  tourner(40000);
  eteint();
}

void s4() {
  demarrer(12, 0);
  alerteTension();
  sim::porteBloquee = true;
  appuiBref();
  tourner(500);
  affiche(0, "ALERTE TENSION");
  affiche(1, "Fermeture...");
  tourner(31000);
  affiche(1, "ERR OBSTACLE");
  tourner(600000);
  allume();
  affiche(0, "ALERTE TENSION");
  affiche(1, "ERR OBSTACLE");
}

void s5() {
  demarrer(12, 0);
  while (millis() < 50000) loop();
  allumerEcran();
  appuyer(1600);
  sim::tensionMv = 4300;
  attendreErreur(ALERTE_TENSION, 20000);
  sim::tensionMv = 5000;
  tourner(500);
  verifie(sim::ecran[0].rfind("Ouv:", 0) == 0, "ligne 1 « Ouv: » (vu " + vu(0) + ")");
  affiche(1, "Tourner encodeur");
}

void s6() {
  demarrer(12, 0, 2000);
  tourner(500);
  affiche(0, "ERR: HORLOGE");
  affiche(1, "Heure aberrante");
  tourner(600000);
  allume();
  affiche(0, "ERR: HORLOGE");
  affiche(1, "Heure aberrante");
}

void s7() {
  demarrer(12, 0);
  bool heure = false, lumiere = false;
  const unsigned long fin = millis() + 10000;
  tourner(500);
  while (millis() < fin) {
    loop();
    heure = heure || estHeure();
    lumiere = lumiere || estLumiere();
  }
  verifie(heure && lumiere, "l'heure et « Lum: » alternent");
  affiche(1, "Porte ouverte");
  tourner(21000);
  eteint();
}

void s8() {
  demarrer(12, 0);
  alerteTension();
  acquitter();
  aucunCode();
  tourner(500);
  for (int i = 0; i < 8; ++i) {
    verifie(estHeure() || estLumiere() || estMoteur(),
            "ligne 1 : l'heure, « Lum: » ou « Mot: », sans reste (vu " + vu(0) + ")");
    tourner(1000);
  }
}

void s9() {
  demarrer(12, 0);
  alerteTension();
  tourner(31000);
  eteint();
  sim::msMoteur = 0;
  appuiBref();
  tourner(1000);
  allume();
  moteurJamaisLance();
}

// Porte bloquée à la fermeture du soir.
void obstacleDuSoir(bool avecAlerte) {
  demarrer(12, 0);
  if (avecAlerte) alerteTension();
  jusqua(17, 0);
  sim::lumiere = 0;
  jusqua(17, 5);
  sim::porteBloquee = true;
  jusqua(17, 12);
  allumerEcran();
  tourner(500);
  affiche(1, "ERR OBSTACLE");
  const uint32_t fin = heureSimulee() + 3600;
  while (heureSimulee() < fin) {
    loop();
    const bool attendu = sim::ecran[1] == complete("ERR OBSTACLE") ||
                         sim::ecran[1] == complete("Fermeture...") ||
                         sim::ecran[1] == complete("Remontee...");
    if (!verifie(attendu, "ligne 2 « ERR OBSTACLE », « Remontee... » ou « Fermeture... » (vu " +
                              vu(1) + ")")) return;
    if (!verifie(sim::ecranAllume, "écran toujours allumé")) return;
  }
}

void s10_sans_alerte() { obstacleDuSoir(false); }
void s10_avec_alerte() { obstacleDuSoir(true); }

void s11() {
  demarrer(12, 0);
  alerteLumiere();
  sim::lumiere = 800;
  jusqua(12, 59, -1, 50);
  allumerEcran();
  jusqua(13, 0, -1, 2);
  aucunCode();
  allumerEcran();  // il a pu s'éteindre de lui-même dès la levée
  tourner(500);
  allume();
  for (int i = 0; i < 8; ++i) {
    verifie(estHeure() || estLumiere() || estMoteur(),
            "ligne 1 : l'heure, « Lum: » ou « Mot: », sans reste (vu " + vu(0) + ")");
    tourner(1000);
  }
}

void s12() {
  demarrer(12, 0);
  alerteTension();
  const unsigned long avant = sim::effacements;
  tourner(10000);
  allume();
  verifie(sim::effacements == avant,
          "aucun clear() en 10 s (vu " + std::to_string(sim::effacements - avant) + ")");
}

void s13() {
  demarrer(12, 0);
  jusqua(17, 0);
  sim::lumiere = 0;
  jusqua(17, 9);
  sim::debordement = false;
  while (!sim::moteurEnMarche()) {
    loop();
    const std::string &l = sim::ecran[1];
    const bool attendu = l == complete("Ferme dans 2mn") || l == complete("Ferme dans 1mn") ||
                         l == complete("Fermeture...");
    if (!verifie(attendu, "ligne 2 : 2mn, 1mn ou Fermeture... (vu " + vu(1) + ")")) return;
  }
  verifie(!sim::debordement, "rien au-delà de la 16e colonne");
}

// --- Brief 0005 -----------------------------------------------------------
// La porte de l'auteur, et les deux délais maximaux à 6 s, son réglage.

const uint8_t BASSE = 5;  // lumière basse, sans lever l'alerte de 13 h

int delaiAuteur = 6;  // les deux délais maximaux, s

void demarrerAuteur(int heure, int minute, double cm = 25, int delaiFermeture = 0) {
  sim::porteAuteur = true;
  sim::placerPorte(cm);
  EEPROM.write(9, delaiAuteur);
  EEPROM.write(10, delaiFermeture ? delaiFermeture : delaiAuteur);
  demarrer(heure, minute);
}

bool enBas() { return sim::hauteurCm() < 0.01; }

// En haut, ou redescendue de 5 %.
void estOuverte(const std::string &quand) {
  verifie(sim::hauteurCm() >= 0.95 * sim::HAUT_CM - 0.01 && porteOuverte && !sim::moteurEnMarche() && etatActuel == ARRET,
          "porte ouverte " + quand);
}
void estFermee(const std::string &quand) {
  verifie(enBas() && !porteOuverte && !sim::moteurEnMarche() && etatActuel == ARRET,
          "porte fermée " + quand);
}
bool erreurFinDeCourse() {
  return erreurActuelle == CAPTEURS_INCOHERENTS || erreurActuelle == FIN_COURSE_HS;
}
void finDeCourseEnErreur() {
  verifie(erreurFinDeCourse() && !sim::moteurEnMarche(),
          "erreur de fin de course, moteur arrêté");
}
void minutes(int n) { tourner(n * 60000UL); }

// Porte ouverte puis basse collée, jusqu'à l'erreur.
void basseColleeEnErreur() {
  tourner(10000);
  sim::basColle = true;
  attendreErreur(FIN_COURSE_HS, 40000);
}

// Appui bref pour fermer, la porte butant à 60 % de sa course.
void fermetureBloquee() {
  tourner(10000);
  sim::obstacleCm = 30;
  allumerEcran();
  appuiBref();
  tourner(15000);
  verifie(etatActuel == ERREUR_OBSTACLE, "obstacle");
}

void p1() {
  demarrerAuteur(12, 0);
  jusqua(14, 0);
  sim::msMoteur = 0;
  sim::basColle = true;
  tourner(28000);
  aucunCode();
  tourner(5000);
  verifie(erreurActuelle == FIN_COURSE_HS, "ERREUR_CAPTEUR_FIN_COURSE_HS");
  moteurJamaisLance();
}

void p2() {
  demarrerAuteur(12, 0);
  jusqua(16, 0);
  sim::lumiere = BASSE;
  jusqua(16, 9, -1, 55);
  sim::msMoteur = 0;
  sim::basColle = true;
  jusqua(16, 10, -1, 55);
  verifie(erreurActuelle == FIN_COURSE_HS, "erreur dans la minute");
  verifie(porteOuverte, "porteOuverte vrai");
  moteurJamaisLance();
}

void p3_haut() {
  sim::basColle = true;
  demarrerAuteur(2, 0, 47.5);
  minutes(2);
  finDeCourseEnErreur();
}

void p3_bas() {
  sim::basColle = true;
  demarrerAuteur(2, 0, 0);
  minutes(2);
  finDeCourseEnErreur();
  verifie(enBas(), "porte en bas à la fin");
}

void p4_nuit() {
  demarrerAuteur(2, 0, 0);
  minutes(2);
  estFermee("à 2 h");
  aucunCode();
}

void p4_jour() {
  demarrerAuteur(12, 0, 0);
  minutes(2);
  estOuverte("à 12 h");
  aucunCode();
}

void p5_collee() {
  demarrerAuteur(12, 0);
  basseColleeEnErreur();
  acquitter();
  attendreErreur(FIN_COURSE_HS, 40000);
  verifie(!sim::moteurEnMarche(), "moteur arrêté");
}

void p5_decollee() {
  demarrerAuteur(12, 0);
  basseColleeEnErreur();
  sim::basColle = false;
  acquitter();
  tourner(40000);
  aucunCode();
  estOuverte("après l'acquittement");
}

void p6() {
  demarrerAuteur(12, 0);
  tourner(10000);
  sim::basColle = true;
  tourner(60000);
  verifie(erreurActuelle == FIN_COURSE_HS, "erreur après 60 s");
  sim::basColle = false;
  tourner(35000);
  aucunCode();
  jusqua(16, 0);
  sim::lumiere = BASSE;
  jusqua(16, 12);
  estFermee("à 16 h 12");
}

void p7() {
  demarrerAuteur(2, 0, 0);
  estFermee("au départ");
  sim::hautColle = true;
  attendreErreur(CAPTEURS_INCOHERENTS, 40000);
}

void p8_tombee() {
  demarrerAuteur(12, 0);
  fermetureBloquee();
  sim::obstacleCm = 0;
  tourner(60000);
  aucunCode();
  allumerEcran();
  appuiBref();
  tourner(30000);
  estFermee("après l'appui bref");
  aucunCode();
}

void p8_collee() {
  demarrerAuteur(12, 0);
  fermetureBloquee();
  sim::basColle = true;
  allumerEcran();
  appuiBref();
  tourner(40000);
  finDeCourseEnErreur();
  verifie(porteOuverte, "porteOuverte vrai");
}

void obstacleDeNuit() {
  demarrerAuteur(12, 0);
  jusqua(22, 58);
  sim::obstacleCm = 30;
  jusqua(23, 1);
  verifie(etatActuel == ERREUR_OBSTACLE, "obstacle à 23 h");
  sim::obstacleCm = 0;
}

void p8_nuit() {
  obstacleDeNuit();
  tourner(1000);
  sim::hauteurMaxCm = 0;
  minutes(12);
  verifie(sim::hauteurMaxCm <= 0.2 * sim::HAUT_CM,
          "pas ouverte de plus de 20 % (vu " + std::to_string(sim::hauteurMaxCm) + " cm)");
  estFermee("12 min après");
  aucunCode();
}

void p8_nuit_collee() {
  obstacleDeNuit();
  tourner(1000);
  sim::basColle = true;
  minutes(12);
  finDeCourseEnErreur();
  verifie(enBas(), "porte en bas à la fin");
}

void p9() {
  demarrerAuteur(12, 0);
  sim::changerAnnee(2000);
  tourner(1000);
  verifie(erreurActuelle == RTC_ABERRANT, "ERREUR_RTC_ABERRANT");
  jusqua(18, 0, RTC_ABERRANT);
  estOuverte("à 18 h");
  sim::lumiere = BASSE;
  minutes(5);
  estOuverte("5 min après la lumière basse");
  minutes(7);
  estFermee("12 min après la lumière basse");
  sim::lumiere = 800;
  tourner(12 * 3600000UL);
  estFermee("12 h après le retour de la lumière");
  verifie(erreurActuelle == RTC_ABERRANT, "l'erreur est là");
}

void p10() {
  demarrerAuteur(12, 0);
  sim::figerHorloge();
  attendreErreur(RTC_FIGE, 300000);
  sim::lumiere = BASSE;
  minutes(12);
  estFermee("12 min après");
}

void p11() {
  sim::horlogeAbsente = true;
  demarrerAuteur(12, 0);
  estFermee("à la fin de setup()");
  tourner(1000);
  verifie(erreurActuelle == RTC_ABERRANT, "ERREUR_RTC_ABERRANT");
  allumerEcran();
  appuiBref();
  tourner(15000);
  estOuverte("après un appui bref");
  sim::lumiere = BASSE;
  minutes(12);
  estFermee("12 min après la lumière basse");
}

// Les essais de fermeture : le moteur arrêté moins de 5 s ne les sépare pas.
struct Essais {
  int nombre = 0;
  unsigned long plusCourtEcart = ~0UL;
  unsigned long fin = 0;
  bool marche = false;
  void suivre() {
    const bool m = sim::moteurEnMarche();
    if (m && !marche && (nombre == 0 || millis() - fin > 5000)) {
      if (nombre > 0 && millis() - fin < plusCourtEcart) plusCourtEcart = millis() - fin;
      ++nombre;
    }
    if (!m && marche) fin = millis();
    marche = m;
  }
};

void sansMontee() {
  verifie(sim::msMonteeEnDescente == 0,
          "jamais de montée pendant une descente (vu " + std::to_string(sim::msMonteeEnDescente) +
              " ms)");
}

void obstacleToutLaNuit(int lumiere) {
  demarrerAuteur(12, 0);
  jusqua(22, 58);
  sim::obstacleCm = 30;
  sim::lumiere = lumiere;
  Essais essais;
  const unsigned long fin = millis() + 2 * 3600000UL;
  while (millis() < fin) {
    loop();
    essais.suivre();
  }
  verifie(essais.nombre >= 9 && essais.nombre <= 13,
          "9 à 13 essais en 2 h (vu " + std::to_string(essais.nombre) + ")");
  verifie(essais.plusCourtEcart >= 590000,
          "590 s entre deux essais (vu " + std::to_string(essais.plusCourtEcart / 1000) + " s)");
  sansMontee();
  sim::obstacleCm = 0;
  minutes(12);
  estFermee("moins de 12 min après le déblocage");
}

void p12_clair() { obstacleToutLaNuit(800); }
void p12_sombre() { obstacleToutLaNuit(BASSE); }

void p13() {
  demarrerAuteur(12, 0);
  jusqua(22, 58);
  sim::obstacleCm = 30;
  jusqua(6, 59);
  sim::obstacleCm = 0;
  jusqua(7, 3);
  estOuverte("à 7 h 03");
  aucunCode();
}

void p14() {
  demarrerAuteur(12, 0);
  sim::tensionMv = 4000;
  attendreErreur(ALERTE_TENSION, 70000);
  sim::basColle = true;
  attendreErreur(FIN_COURSE_HS, 40000);
}

void p15() {
  demarrerAuteur(2, 0, 0);
  jusqua(7, 0, -1, 2);  // coincée en montant
  sim::porteBloquee = true;
  jusqua(7, 5);
  sim::porteBloquee = false;
  jusqua(16, 0);
  sim::lumiere = BASSE;
  jusqua(16, 30);
  estFermee("à 16 h 30");
}

void p16() {
  demarrerAuteur(2, 0, 0);
  sim::hautMuet = true;
  allumerEcran();
  appuiBref();
  tourner(10000);
  verifie(etatActuel == ERREUR_OBSTACLE, "ERREUR_OBSTACLE");
  jusqua(16, 0);
  sim::lumiere = BASSE;
  jusqua(16, 30);
  estFermee("à 16 h 30");
}

void gardeLaPlace() {
  sim::msMoteur = 0;
  sim::lumiere = BASSE;
  tourner(3600000UL);
  verifie(erreurActuelle == FIN_COURSE_HS, "l'erreur de fin de course garde la place");
  moteurJamaisLance();
}

void p17_capteur_puis_horloge() {
  demarrerAuteur(1, 0, 0);
  allumerEcran();
  appuiBref();
  tourner(10000);
  sim::basColle = true;
  attendreErreur(FIN_COURSE_HS, 40000);
  sim::changerAnnee(2000);
  gardeLaPlace();
}

void p17_horloge_puis_capteur() {
  demarrerAuteur(12, 0);
  sim::changerAnnee(2000);
  tourner(10000);
  sim::basColle = true;
  attendreErreur(FIN_COURSE_HS, 40000);
  gardeLaPlace();
}

void p18() {
  demarrerAuteur(12, 0);
  jusqua(22, 58);
  sim::obstacleCm = 30;
  jusqua(23, 1);
  verifie(etatActuel == ERREUR_OBSTACLE, "obstacle à 23 h");
  allumerEcran();
  appuyer(1600);
  sim::obstacleCm = 0;
  minutes(12);
  estFermee("moins de 12 min après");
  aucunCode();
}

void p19() {
  demarrerAuteur(0, 55, 0);
  jusqua(1, 0);
  allumerEcran();
  appuiBref();
  minutes(9);
  estOuverte("9 min après");
  minutes(2);
  estFermee("11 min après");
}

void p20() {
  demarrerAuteur(12, 0);
  jusqua(16, 0);
  sim::obstacleCm = 30;
  sim::lumiere = BASSE;
  jusqua(22, 0);
  sansMontee();
}

void p21() {
  demarrerAuteur(12, 0, 25, 30);
  jusqua(22, 58);
  sim::obstacleCm = 30;
  jusqua(3, 0);
  sim::obstacleCm = 0;
  minutes(13);
  estFermee("13 min après le déblocage");
}

// La porte est ouverte à la main 604 s avant l'instant voulu pour l'essai.
void essaiACheval(int avant) {
  demarrerAuteur(6, 30, 0);
  const int clic = 7 * 3600 - avant - 604;
  jusqua(clic / 3600, clic / 60 % 60, -1, clic % 60);
  allumerEcran();
  appuiBref();
  tourner(10000);
  sim::obstacleCm = 30;
  jusqua(6, 59, -1, 59 - avant > 0 ? 59 - avant : 0);
  sim::msMoteur = 0;
  jusqua(7, 0);
  verifie(sim::msMoteur > 0, "un essai lancé avant 7 h");
  jusqua(7, 0, -1, 30);
  sim::obstacleCm = 0;
  jusqua(7, 4);
  estOuverte("à 7 h 04");
  aucunCode();
}

void p22_5() { essaiACheval(5); }
void p22_20() { essaiACheval(20); }
void p22_40() { essaiACheval(40); }
void p22_58() { essaiACheval(58); }

void p23() {
  demarrerAuteur(12, 0);
  tourner(10000);
  allumerEcran();
  appuiBref();
  tourner(1000);
  sim::basColle = true;
  tourner(300);
  sim::basColle = false;
  tourner(20000);
  estFermee("20 s après");
  aucunCode();
}

void p24() {
  sim::basColle = true;
  demarrerAuteur(12, 0, 0);
  tourner(5000);
  allumerEcran();
  appuiBref();
  tourner(15000);
  estOuverte("après l'appui bref");
}

void p25() {
  demarrerAuteur(12, 0);
  tourner(10000);
  sim::hautColle = true;
  jusqua(16, 0);
  sim::lumiere = BASSE;
  jusqua(17, 0);
  estFermee("le soir");
}

void p26() {
  demarrerAuteur(12, 0);
  jusqua(22, 55);
  sim::lumiere = BASSE;
  jusqua(23, 31);
  estFermee("à 23 h 31");
  eteint();
}

// --- Brief 0006 -----------------------------------------------------------

const int REGLAGE_JOUR = 11;  // le premier des cinq réglages de date et d'heure

void demarrerDate(int annee, int mois, int jour, int heure, int minute) {
  sim::reglerDate(annee, mois, jour, heure, minute);
  setup();
  sim::msMoteur = 0;
}

void heureOuverture7h42() {
  EEPROM.write(0, 7);
  EEPROM.write(1, 42);
}

// Un cran par passage dans loop(), dans un sens (+1) ou l'autre (-1).
void crans(int n) {
  for (int i = 0; i < (n < 0 ? -n : n); ++i) {
    sim::positionEncodeur += n > 0 ? -4 : 4;
    loop();
    tourner(20);
  }
}

void tourneJusqua(const int &valeur, int cible) {
  for (int i = 0; i < 100 && valeur != cible; ++i) crans(valeur < cible ? 1 : -1);
  verifie(valeur == cible, "réglage à " + std::to_string(cible) +
                               " (vu " + std::to_string(valeur) + ")");
}

void dansLeReglage(int rang) {
  verifie(modeActuel == rang, "réglage " + std::to_string(rang) + " (vu " +
                                  std::to_string(modeActuel) + ")");
}

// Les dix premiers réglages traversés sans tourner.
void allerAuxReglagesDeDate() {
  allumerEcran();
  appuyer(1600);
  for (int i = 0; i < 10; ++i) appuiBref();
  dansLeReglage(REGLAGE_JOUR);
}

// Depuis le réglage du jour, jusqu'à la sortie.
void regler(int jour, int mois, int annee, int heure, int minute) {
  tourneJusqua(regleJour, jour);
  appuiBref();
  tourneJusqua(regleMois, mois);
  appuiBref();
  tourneJusqua(regleAnnee, annee);
  appuiBref();
  tourneJusqua(regleHeure, heure);
  appuiBref();
  tourneJusqua(regleMinute, minute);
  appuiBref();
}

void horloge(int annee, int mois, int jour, int heure, int minute) {
  const DateTime t(sim::heureHorloge());
  char vu[40];
  std::snprintf(vu, sizeof vu, "%d/%d/%d %d:%d:%d", t.day(), t.month(), t.year(), t.hour(),
                t.minute(), t.second());
  verifie(t.year() == annee && t.month() == mois && t.day() == jour && t.hour() == heure &&
              t.minute() == minute && t.second() <= 1,
          "horloge au " + std::to_string(jour) + "/" + std::to_string(mois) + "/" +
              std::to_string(annee) + " " + std::to_string(heure) + ":" + std::to_string(minute) +
              " (vu " + vu + ")");
}

// L'heure que montre l'écran, ou rien s'il montre autre chose.
std::string heureVue() { return estHeure() ? sim::ecran[0].substr(0, 5) : ""; }

void ecranMontre(const std::string &heure) {
  allumerEcran();
  std::string vue;
  for (int i = 0; i < 80 && vue.empty(); ++i) {
    tourner(100);
    vue = heureVue();
  }
  verifie(vue == heure, "écran à " + heure + " (vu « " + vue + " »)");
}

// Basse collée à 18 h, erreur acquittée, puis basse libérée à 20 h.
void collageAcquitte() {
  jusqua(18, 0);
  sim::basColle = true;
  tourner(40000);
  verifie(erreurFinDeCourse(), "erreur de fin de course");
  acquitter();
  tourner(40000);
  verifie(erreurFinDeCourse(), "l'erreur revient");
  jusqua(20, 0);
  sim::basColle = false;
  tourner(35000);
  aucunCode();
  jusqua(23, 15);
}

void h0_contacts() {
  demarrer(12, 0);
  collageAcquitte();
  fermee("à 23 h 15");
}

void h0_verification() {
  demarrerAuteur(12, 0);
  collageAcquitte();
  estFermee("à 23 h 15");
}

void h1() {
  auto local = [](int annee, int mois, int jour, int heure, int minute, int attendue) {
    sim::reglerDate(annee, mois, jour, heure, minute);
    const DateTime t = heureLocale();
    return t.hour() == attendue && t.minute() == minute && t.day() == jour;
  };
  int fautes = 0;
  for (const Bascule &b : BASCULES) {
    fautes += !local(b.annee, 3, b.mars, 1, 59, 1) + !local(b.annee, 3, b.mars, 2, 0, 3) +
              !local(b.annee, 10, b.octobre, 1, 59, 2) + !local(b.annee, 10, b.octobre, 2, 0, 2);
  }
  verifie(fautes == 0, "aucun écart à la table (vu " + std::to_string(fautes) + ")");
}

void h2_juillet() {
  heureOuverture7h42();
  demarrerDate(2027, 7, 1, 6, 0);
  jusqua(6, 41);
  fermee("à 6 h 41 à l'horloge");
  jusqua(6, 42, -1, 30);
  ouverte("à 6 h 42 à l'horloge");
}

void h2_decembre() {
  heureOuverture7h42();
  demarrerDate(2027, 12, 1, 6, 0);
  jusqua(7, 41);
  fermee("à 7 h 41");
  jusqua(7, 42, -1, 30);
  ouverte("à 7 h 42");
}

// Les heures successives de l'écran, gardé allumé, jusqu'à l'instant donné.
std::vector<std::string> heuresAffichees(int heure, int minute) {
  std::vector<std::string> vues;
  const uint32_t fin = heure * 3600 + minute * 60;
  while (heureSimulee() % 86400 < fin) {
    derniereActivite = millis();
    allumerLCD();
    loop();
    const std::string h = heureVue();
    if (!h.empty() && (vues.empty() || vues.back() != h)) vues.push_back(h);
  }
  return vues;
}

void changementDHeure(int mois, int jour, int depart, const std::string &avant, const std::string &apres) {
  demarrerDate(2027, mois, jour, depart, 30);
  jusqua(1, 58);
  const std::vector<std::string> vues = heuresAffichees(2, 2);
  bool saut = false;
  for (size_t i = 1; i < vues.size(); ++i) saut = saut || (vues[i - 1] == avant && vues[i] == apres);
  verifie(saut, "l'écran passe de " + avant + " à " + apres);
  fermee("après le changement d'heure");
  verifie(sim::msMoteur == 0, "la porte n'a pas bougé");
  jusqua(12, 0);
  ouverte("à midi");
  verifie(sim::msMoteur <= sim::COURSE_MS + 100, "ouverte une seule fois");
}

void h3_mars() { changementDHeure(3, 27, 23, "01:59", "03:00"); }
void h3_octobre() { changementDHeure(10, 30, 22, "02:59", "02:00"); }

void h4() {
  heureMaximum(23, 0);
  demarrerDate(2027, 7, 1, 22, 30);
  fermee("à la fin de setup()");
}

void h5() {
  demarrer(12, 0);
  allerAuxReglagesDeDate();
  for (int i = 0; i < 5; ++i) appuiBref();
  dansLeReglage(MODE_NORMAL);
  verifie(sim::ecritures == 0, "horloge non écrite");
  const int attendu[] = {7, 0, 16, 0, 23, 0, 100, 0, 10, 15, 30};
  for (int i = 0; i < 11; ++i) {
    verifie(EEPROM.read(i) == attendu[i], "réglage enregistré à l'adresse " + std::to_string(i));
  }
}

void h6_ete() {
  demarrer(12, 0);
  allerAuxReglagesDeDate();
  regler(15, 7, 2027, 14, 5);
  horloge(2027, 7, 15, 13, 5);
  ecranMontre("14:05");
}

void h6_minuit() {
  demarrer(12, 0);
  allerAuxReglagesDeDate();
  regler(1, 7, 2027, 0, 30);
  horloge(2027, 6, 30, 23, 30);
}

void h6_mars() {
  demarrer(12, 0);
  allerAuxReglagesDeDate();
  regler(28, 3, 2027, 2, 30);
  horloge(2027, 3, 28, 2, 30);
  tourner(5000);
  aucunCode();
}

void trenteEtUnFevrier(int annee, int dernier) {
  demarrer(12, 0);
  allerAuxReglagesDeDate();
  tourneJusqua(regleJour, 31);
  appuiBref();
  tourneJusqua(regleMois, 2);
  appuiBref();
  tourneJusqua(regleAnnee, annee);
  appuiBref();
  appuiBref();
  appuiBref();
  horloge(annee, 2, dernier, 12, 0);
}

void h7_2028() { trenteEtUnFevrier(2028, 29); }
void h7_2027() { trenteEtUnFevrier(2027, 28); }

void h8() {
  demarrer(12, 0);
  allerAuxReglagesDeDate();
  crans(1);
  appuiBref();
  crans(1);
  appuiBref();
  crans(1);
  appuiBref();
  crans(1);
  tourner(31000);
  dansLeReglage(MODE_NORMAL);
  verifie(sim::ecritures == 0, "horloge non écrite");
}

void apresReglage() {
  tourner(30000);
  aucunCode();
  verifie(!sim::ledAllumee(), "LED éteinte");
  ouverte("30 s après");
  verifie(!sim::horlogeAPerduLHeure, "lostPower() faux");
}

void h9_perdue() {
  sim::horlogeAPerduLHeure = true;
  demarrer(12, 0, 2000);
  tourner(1000);
  fermee("au départ");
  verifie(erreurActuelle == RTC_ABERRANT, "ERREUR_RTC_ABERRANT");
  allumerEcran();
  appuyer(2000);
  dansLeReglage(REGLAGE_JOUR);
  bool vue = false;  // le jour clignote
  for (int i = 0; i < 20 && !vue; ++i) {
    tourner(100);
    vue = sim::ecran[0] == "Date: 01/01/2027";
  }
  verifie(vue, "« Date: 01/01/2027 » (vu " + vu(0) + ")");
  regler(1, 1, 2027, 14, 0);
  apresReglage();
}

void h9_figee() {
  demarrer(12, 0);
  sim::figerHorloge();
  attendreErreur(RTC_FIGE, 300000);
  sim::lumiere = BASSE;
  minutes(12);
  fermee("par la lumière");
  sim::lumiere = 800;
  sim::reparerHorloge();
  allumerEcran();
  appuyer(2000);
  dansLeReglage(REGLAGE_JOUR);
  regler(1, 1, 2027, 14, 0);
  apresReglage();
}

void h10_long() {
  demarrer(12, 0, 2000);
  tourner(1000);
  allumerEcran();
  sim::appui = true;
  bool jamais = true;
  const unsigned long fin = millis() + 5500;
  while (millis() < fin) {
    loop();
    jamais = jamais && modeActuel == MODE_NORMAL;
  }
  sim::appui = false;
  tourner(100);
  verifie(jamais && modeActuel == MODE_NORMAL, "jamais les réglages");
}

void h10_eteint() {
  demarrer(12, 0);
  tourner(31000);
  sim::changerAnnee(2000);
  tourner(1000);
  eteint();
  appuyer(2000);
  allume();
  dansLeReglage(MODE_NORMAL);
}

void h11_fin_de_course() {
  sim::deuxFinsDeCourse = true;
  demarrer(12, 0);
  allumerEcran();
  appuyer(2000);
  dansLeReglage(MODE_NORMAL);
}

void h11_alerte() {
  demarrer(12, 0);
  alerteTension();
  appuyer(2000);
  dansLeReglage(MODE_NORMAL);
}

void h12_2031() {
  demarrer(12, 0, 2031);
  tourner(5000);
  aucunCode();
  ouverte("à midi");
}

void annee_refusee(int annee) {
  demarrer(12, 0);
  sim::changerAnnee(annee);
  tourner(1000);
  verifie(erreurActuelle == RTC_ABERRANT, "ERREUR_RTC_ABERRANT");
}
void h12_2100() { annee_refusee(2100); }
void h12_2000() { annee_refusee(2000); }

void h13() {
  demarrer(12, 0);
  allerAuxReglagesDeDate();
  sim::debordement = false;
  for (int rang = 0; rang < 5; ++rang) {
    int ecrits = 0;
    bool complets = true;
    const unsigned long fin = millis() + 2000;
    while (millis() < fin) {
      sim::ecran[0] = sim::ecran[1] = std::string(sim::COLONNES, '#');
      loop();
      if (sim::ecran[0] == std::string(sim::COLONNES, '#')) continue;
      ++ecrits;
      complets = complets && sim::ecran[0].find('#') == std::string::npos &&
                 sim::ecran[1].find('#') == std::string::npos;
    }
    verifie(ecrits > 5 && complets,
            "réglage " + std::to_string(REGLAGE_JOUR + rang) + " : lignes de 16 caractères");
    appuiBref();
  }
  verifie(!sim::debordement, "rien au-delà de la 16e colonne");
}

void h14_temoin() {
  sim::horlogeAPerduLHeure = true;
  demarrer(12, 0);
  tourner(1000);
  allerAuxReglagesDeDate();
  for (int i = 0; i < 5; ++i) appuiBref();
  tourner(5000);
  verifie(sim::ecritures == 0 && sim::horlogeAPerduLHeure, "horloge non écrite, témoin gardé");
  verifie(sim::msMoteur == 0, "la porte ne bouge pas");
}

void h14_erreur() {
  demarrer(12, 0, 2000);
  tourner(1000);
  allumerEcran();
  appuyer(2000);
  dansLeReglage(REGLAGE_JOUR);
  for (int i = 0; i < 5; ++i) appuiBref();
  tourner(5000);
  verifie(sim::ecritures == 0 && erreurActuelle == RTC_ABERRANT, "horloge non écrite, erreur gardée");
  verifie(sim::msMoteur == 0, "la porte ne bouge pas");
}

void h15_ouvre() {
  heureOuverture7h42();
  demarrer(7, 40);
  fermee("au départ");
  allerAuxReglagesDeDate();
  regler(regleJour, regleMois, regleAnnee, 7, 45);
  tourner(10000);
  ouverte("après le réglage");
}

void h15_ferme() {
  heureOuverture7h42();
  demarrer(7, 41);
  jusqua(7, 43);
  ouverte("à 7 h 43");
  allerAuxReglagesDeDate();
  regler(regleJour, regleMois, regleAnnee, 23, 30);
  minutes(11);
  fermee("11 min après");
  minutes(49);
  fermee("une heure après");
}

void h15_perdue() {
  sim::horlogeAPerduLHeure = true;
  demarrer(12, 0);
  fermee("au départ");
  allerAuxReglagesDeDate();
  appuiBref();
  appuiBref();
  appuiBref();
  crans(1);
  crans(-1);
  appuiBref();
  appuiBref();
  tourner(10000);
  ouverte("après le réglage");
}

// Sans module d'horloge, une erreur est là dès le premier passage : les réglages
// ne s'ouvrent pas. L'essai y entre donc avant de faire disparaître le module.
void h16() {
  demarrer(12, 0);
  allumerEcran();
  appuyer(1600);
  horlogeAbsente = true;
  for (int i = 0; i < 10; ++i) appuiBref();
  dansLeReglage(MODE_NORMAL);
  allumerEcran();
  appuyer(2000);
  dansLeReglage(MODE_NORMAL);
}

// --- Brief 0007 -----------------------------------------------------------

// Fermeture lancée à la main, porte ouverte depuis le démarrage.
void fermetureManuelle() {
  tourner(5000);
  allumerEcran();
  appuiBref();
  tourner(1000);
  verifie(etatActuel == FERMETURE, "fermeture lancée");
}

void m8_fermeture() {
  demarrerAuteur(12, 0);
  fermetureManuelle();
  sim::busCoince = true;
  sim::msContreButee = 0;
  tourner(100);  // le premier échange dépasse le délai
  sim::octetsEnMarche = 0;
  tourner(15000);
  verifie(sim::octetsEnMarche == 0, "écran non rafraîchi moteur en marche (vu " +
                                        std::to_string(sim::octetsEnMarche) + " octets)");
  verifie(sim::msContreButee < 300, "moins de 0,3 s contre la butée (vu " +
                                        std::to_string(sim::msContreButee) + " ms)");
  estFermee("bus coincé");
}

void m8_libere() {
  demarrerAuteur(12, 0);
  fermetureManuelle();
  sim::busCoince = true;
  tourner(3000);
  sim::busCoince = false;
  minutes(2);
  aucunCode();
  estFermee("2 min après");
}

void m8_demarrage() {
  sim::busCoince = true;
  demarrerAuteur(12, 0);
  verifie(enBas() && !sim::moteurEnMarche(), "setup() fini, porte en bas");
  verifie(millis() < 60000, "setup() en moins d'une minute");
}

// La nuit, vingt pannes de bus de 1 s, une par minute.
void m9_breves() {
  demarrerAuteur(2, 0, 0);
  sim::msMoteur = 0;
  for (int i = 0; i < 20; ++i) {
    sim::busCoince = true;
    tourner(1000);
    sim::busCoince = false;
    tourner(59000);
    aucunCode();
  }
  moteurJamaisLance();
  estFermee("après les pannes");
}

void m9_longue() {
  demarrerAuteur(2, 0, 0);
  minutes(3);
  sim::busCoince = true;
  minutes(5);
  verifie(erreurActuelle == RTC_FIGE, "ERREUR_RTC_FIGE");
}

// « Forcer » : 2 500 mA quand la porte est bloquée ou en haut.
void demarrerForce(int heure, int minute, double cm = 25) {
  sim::forceSiBloque = true;
  demarrerAuteur(heure, minute, cm);
}

void ouvertureHauteMuette(int courant) {
  sim::courantMa = courant;
  demarrerForce(2, 0, 0);
  sim::hautMuet = true;
  allumerEcran();
  appuiBref();
  unsigned long arrivee = 0;
  for (int i = 0; i < 1500 && sim::moteurEnMarche(); ++i) {
    loop();
    if (!arrivee && sim::hauteurCm() >= sim::HAUT_CM - 0.001) arrivee = millis();
  }
  verifie(arrivee && !sim::moteurEnMarche() && millis() - arrivee <= 1000,
          "moteur arrêté au plus 1 s après l'arrivée en haut (vu " +
              std::to_string(millis() - arrivee) + " ms)");
  verifie(etatActuel == ERREUR_OBSTACLE && porteOuverte, "obstacle, porte crue ouverte");
  tourner(500);
  affiche(1, "ERR MOTEUR FORCE");
}

void m1() { ouvertureHauteMuette(300); }
void m10() { ouvertureHauteMuette(-300); }

void m2() {
  demarrerForce(12, 0);
  jusqua(22, 59);
  sim::porteBloquee = true;
  heureMaximum(23, 0);
  sim::msMoteur = 0;
  jusqua(23, 5);
  verifie(sim::msMoteur > 0 && sim::msMoteur < 1500,
          "moins de 1,5 s de moteur à 23 h 05 (vu " + std::to_string(sim::msMoteur) + " ms)");
  jusqua(1, 0);
  verifie(sim::msMoteur < 80000,
          "moins de 80 s à 1 h (vu " + std::to_string(sim::msMoteur) + " ms)");
  sim::porteBloquee = false;
  jusqua(1, 15);
  estFermee("à 1 h 15");
  aucunCode();
}

void m3_demarrage() {
  sim::dureeDemarrageMs = 450;
  demarrerForce(12, 0);
  fermetureManuelle();
  tourner(15000);
  estFermee("après la fermeture");
  aucunCode();
  ligneMoteur("Mot: 300mA 12.1V");
}

// Une pointe au milieu d'une fermeture
void pointe(unsigned long duree) {
  demarrerForce(12, 0);
  fermetureManuelle();
  sim::courantMa = 2500;
  tourner(duree);
  sim::courantMa = 300;
}

void m3_pointe_courte() {
  pointe(200);
  tourner(15000);
  estFermee("après la pointe de 200 ms");
}

void m3_pointe_longue() {
  pointe(500);
  verifie(!sim::moteurEnMarche() && etatActuel == ERREUR_OBSTACLE, "arrêt à la pointe de 500 ms");
}

void m4_cycle() {
  sim::capteurFou = true;
  demarrerForce(12, 0);
  estOuverte("au démarrage");
  jusqua(23, 30);
  estFermee("30 min après l'heure maximum");
}

void m4_bloquee() {
  sim::capteurFou = true;
  demarrerForce(12, 0);
  tourner(5000);
  sim::porteBloquee = true;
  for (int essai = 1; essai <= 3; ++essai) {
    allumerEcran();
    appuiBref();
    const unsigned long debut = sim::msMoteur;
    tourner(30000);
    const unsigned long duree = sim::msMoteur - debut;
    if (essai < 3) {
      verifie(duree < 2000, "essai " + std::to_string(essai) + " : arrêt au courant (vu " +
                                std::to_string(duree) + " ms)");
    } else {
      verifie(duree >= delaiAuteur * 1000UL,
              "troisième essai jusqu'au délai (vu " + std::to_string(duree) + " ms)");
    }
  }
}

void m5() {
  sim::capteurPresent = false;
  demarrerForce(12, 0);
  verifie(erreurActuelle == ALERTE_COURANT, "ALERTE_CAPTEUR_COURANT");
  estOuverte("au démarrage");
  jusqua(23, 15);
  estFermee("la nuit");
  sim::capteurPresent = true;
  jusqua(7, 3);
  estOuverte("à 7 h 03");
  aucunCode();
}

void m6() {
  demarrerForce(12, 0);
  fermetureManuelle();
  tourner(500);
  sim::capteurPresent = false;
  tourner(15000);
  estFermee("capteur perdu en route");
}

void tensionBasse(int tension) {
  sim::tension12Mv = sim::tension12ReposMv = tension;
  demarrerForce(12, 0);
  verifie(erreurActuelle == ALERTE_TENSION, "ALERTE_TENSION");
  estOuverte("au démarrage");
}

void m7_9v() { tensionBasse(9000); }
void m7_fil() { tensionBasse(0); }

void m7_repos() {
  sim::tension12ReposMv = 9000;
  demarrerForce(12, 0);
  fermetureManuelle();
  tourner(15000);
  estFermee("après la fermeture");
  aucunCode();
}

void m12_tension_apres_courant() {
  sim::capteurPresent = false;
  demarrerForce(12, 0);
  verifie(erreurActuelle == ALERTE_COURANT, "ALERTE_CAPTEUR_COURANT");
  sim::tensionMv = 4000;
  attendreErreur(ALERTE_TENSION, 70000);
}

void m12_courant_apres_tension() {
  demarrerForce(12, 0);
  sim::tensionMv = 4000;
  attendreErreur(ALERTE_TENSION, 70000);
  sim::capteurPresent = false;
  allumerEcran();
  appuiBref();
  tourner(15000);
  estFermee("sans capteur");
  verifie(erreurActuelle == ALERTE_TENSION, "l'alerte de tension reste");
}

void m12_erreur() {
  sim::capteurPresent = false;
  demarrerForce(12, 0);
  sim::changerAnnee(2000);
  tourner(1000);
  verifie(erreurActuelle == RTC_ABERRANT, "ERREUR_RTC_ABERRANT");
  sim::lumiere = BASSE;
  minutes(12);
  estFermee("par la lumière");
  verifie(erreurActuelle == RTC_ABERRANT, "l'erreur reste une erreur");
}

void m12_acquittee() {
  sim::tension12Mv = 9000;
  demarrerForce(12, 0);
  verifie(erreurActuelle == ALERTE_TENSION, "ALERTE_TENSION");
  acquitter();
  minutes(5);
  aucunCode();
  allumerEcran();
  appuiBref();
  tourner(15000);
  verifie(erreurActuelle == ALERTE_TENSION, "elle revient après un mouvement");
}

// Les textes vus moteur en marche, dans une calibration.
void vus(const std::vector<std::pair<std::string, bool>> &attendus) {
  std::set<std::pair<std::string, bool>> ensemble;
  for (const auto &a : attendus) ensemble.insert({complete(a.first), a.second});
  std::string liste;
  for (const auto &v : sim::vusEnMarche) {
    liste += " « " + v.first + (v.second ? " » en montant," : " » en descendant,");
  }
  verifie(sim::vusEnMarche == ensemble, "textes moteur en marche (vus" + liste + ")");
}

void m11_calibration() {
  demarrerAuteur(12, 0, 0);
  vus({{"Verif. capteur", true}, {"Fermeture...", false}, {"Ouverture...", true}});
  verifie(!sim::debordement, "rien au-delà de la 16e colonne");
}

void m11_calibration_collee() {
  sim::basColle = true;
  demarrerAuteur(12, 0, 0);
  vus({{"Verif. capteur", true}, {"Descente...", false}});
}

// Corde à reprendre, puis une erreur acquittée : la calibration remonte.
void m11_calibration_remontee() {
  demarrerAuteur(12, 0);
  fermetureBloquee();
  sim::obstacleCm = 0;
  sim::deuxFinsDeCourse = true;
  allumerEcran();
  appuiBref();
  tourner(5000);
  verifie(erreurActuelle == CAPTEURS_INCOHERENTS, "ERREUR_CAPTEURS_INCOHERENTS");
  sim::deuxFinsDeCourse = false;
  sim::vusEnMarche.clear();
  acquitter();
  verifie(sim::vusEnMarche.count({complete("Remontee..."), true}) == 1, "« Remontee... » en montant");
  verifie(sim::vusEnMarche.count({complete("Fermeture..."), false}) == 1,
          "« Fermeture... » en descendant");
  verifie(sim::vusEnMarche.count({complete("Fermeture..."), true}) == 0,
          "jamais « Fermeture... » en montant");
}

void m11_remontee() {
  demarrerAuteur(12, 0);
  fermetureBloquee();
  affiche(1, "ERR OBSTACLE");
  allumerEcran();
  appuiBref();
  tourner(500);
  affiche(1, "Remontee...");
  verifie(sim::moteurEnMarche(), "moteur en marche");
}

// Basse collée découverte par une remontée : la redescente s'annonce.
void m11_descente() {
  demarrerAuteur(12, 0);
  fermetureBloquee();
  sim::basColle = true;
  sim::vusEnMarche.clear();
  allumerEcran();
  appuiBref();
  tourner(40000);
  verifie(sim::vusEnMarche.count({complete("Descente..."), false}) == 1,
          "« Descente... » en descendant");
}

// Une fermeture avec ce courant et cette tension, puis le relevé.
void releve(int courant, int tension, const std::string &texte) {
  demarrerForce(12, 0);
  sim::courantMa = courant;
  sim::tension12Mv = tension;
  tourner(5000);
  allumerEcran();
  appuiBref();
  tourner(15000);
  if (erreurActuelle == ALERTE_TENSION) acquitter();
  sim::debordement = false;
  ligneMoteur(texte);
  verifie(!sim::debordement, "rien au-delà de la 16e colonne");
}

void m11_5() { releve(5, 12100, "Mot:   5mA 12.1V"); }
void m11_45() { releve(45, 9000, "Mot:  45mA  9.0V"); }
void m11_320() { releve(320, 12100, "Mot: 320mA 12.1V"); }
void m11_819() { releve(819, 12100, "Mot:>819mA 12.1V"); }

void m11_absent() {
  sim::capteurPresent = false;
  demarrerForce(12, 0);
  allumerEcran();
  tourner(500);
  affiche(0, "ALERTE COURANT");
  acquitter();
  ligneMoteur("Mot: ?");
}

// Trois pages de 3 s : l'heure, la lumière, le relevé. Aucune mesure de nuit,
// porte en bas : pas encore de relevé.
void m11_tour() {
  demarrerForce(2, 0, 0);
  allumerEcran();
  ligneMoteur("Mot: ?");
  const unsigned long debut = millis();
  while (estMoteur()) loop();
  verifie(millis() - debut > 2500 && millis() - debut < 3500, "relevé affiché 3 s");
  verifie(estHeure(), "puis l'heure (vu " + vu(0) + ")");
  tourner(3200);
  verifie(estLumiere(), "puis la lumière (vu " + vu(0) + ")");
  tourner(3200);
  verifie(estMoteur(), "puis le relevé (vu " + vu(0) + ")");
}

// Le bus lâche entre l'interrogation de l'horloge et sa lecture.
void m9_lecture_ratee() {
  demarrerAuteur(12, 0);
  tourner(5000);
  sim::lecturesRatees = 1000000;
  tourner(5000);
  aucunCode();
  verifie(heureLocale().year() == 2026, "heure fausse jamais retenue");
  sim::lecturesRatees = 0;
}

struct Cas {
  const char *critere;
  const char *titre;
  void (*essai)();
};

const Cas CAS[] = {
  {"E1", "cycle normal", e1},
  {"E2", "réglages pendant une fermeture", e2},
  {"E3", "appui bref pendant une alerte de tension", e3},
  {"E4", "alerte de tension pendant une fermeture", e4},
  {"E5", "porte bloquée pendant une alerte", e5},
  {"E6", "démarrage à 2 h", e6},
  {"E7", "démarrage à 23 h 10", e7},
  {"E8", "démarrage à 6 h 59", e8_matin},
  {"E8", "démarrage à 12 h", e8_midi},
  {"E8", "démarrage à 20 h", e8_soir},
  {"E9", "horloge perdue et année 2000, à 0 h", e9_tout},
  {"E9", "année 2000 seule, à 12 h", e9_annee},
  {"E9", "lostPower() seul, à 12 h", e9_perte},
  {"E10", "nuit tombée pendant une alerte de tension", e10},
  {"E11", "alerte de lumière : fermeture à l'heure maximum", e11},
  {"E12", "une baisse de tension n'efface pas l'alerte de lumière", e12},
  {"E13", "une alerte n'efface pas une erreur d'horloge", e13},
  {"E14", "l'alerte de lumière remplace celle de tension", e14},
  {"E15", "une alerte n'efface pas une erreur de fins de course", e15},
  {"E16", "heure maximum à 0 h 30, démarrage à 12 h", e16_apres_minuit_12h},
  {"E16", "heure maximum à 0 h 30, démarrage à 23 h", e16_apres_minuit_23h},
  {"E16", "heure maximum à 0 h 30, démarrage à 2 h", e16_apres_minuit_2h},
  {"E16", "heure maximum égale à l'ouverture, démarrage à 2 h", e16_egale_ouverture},
  {"A1", "basse réparée, porte ouverte", a1},
  {"A2", "haute réparée, porte fermée", a2},
  {"A3", "deux fins de course toujours actives", a3},
  {"A4", "porte débloquée, de jour", a4},
  {"A5", "porte débloquée, de nuit", a5},
  {"A6", "porte toujours bloquée", a6},
  {"A7", "appui sur une alerte de tension", a7},
  {"A8", "obstacle conservé après une alerte", a8},
  {"A9", "appui de 3 s pendant une erreur", a9},
  {"A10", "acquittement pendant une fermeture", a10},
  {"A11", "erreur d'horloge par-dessus les fins de course", a11},
  {"A12", "basse réparée, de nuit", a12},
  {"A13", "horloge figée : la porte reste fermée", a13},
  {"A14", "erreur survenue dans les réglages", a14},
  {"A15", "sans code, les réglages s'ouvrent", a15},
  {"S1", "alerte de tension : porte, extinction et LED", s1},
  {"S2", "alerte de lumière", s2},
  {"S3", "temporisation pendant une alerte", s3},
  {"S4", "obstacle pendant une alerte", s4},
  {"S5", "alerte pendant les réglages", s5},
  {"S6", "erreur d'horloge", s6},
  {"S7", "sans code", s7},
  {"S8", "alerte acquittée", s8},
  {"S9", "appui sur écran éteint pendant une alerte", s9},
  {"S10", "obstacle du soir, sans alerte", s10_sans_alerte},
  {"S10", "obstacle du soir, alerte de tension", s10_avec_alerte},
  {"S11", "alerte de lumière levée seule", s11},
  {"S12", "aucun effacement", s12},
  {"S13", "fin de temporisation", s13},
  {"P1", "basse collée en journée", p1},
  {"P2", "basse collée avant la fermeture", p2},
  {"P3", "démarrage de nuit, basse collée, porte en haut", p3_haut},
  {"P3", "démarrage de nuit, basse collée, porte en bas", p3_bas},
  {"P4", "démarrage sain à 2 h", p4_nuit},
  {"P4", "démarrage sain à 12 h", p4_jour},
  {"P5", "acquittement, basse toujours collée", p5_collee},
  {"P5", "acquittement, basse décollée", p5_decollee},
  {"P6", "une poule sur la basse", p6},
  {"P7", "haute collée, porte fermée", p7},
  {"P8", "porte tombée après un obstacle", p8_tombee},
  {"P8", "obstacle puis basse collée", p8_collee},
  {"P8", "porte tombée la nuit", p8_nuit},
  {"P8", "porte tombée la nuit, basse collée", p8_nuit_collee},
  {"P9", "année 2000 : la lumière ferme", p9},
  {"P10", "horloge figée : la lumière ferme", p10},
  {"P11", "horloge absente au démarrage", p11},
  {"P12", "obstacle de nuit, lumière à 800", p12_clair},
  {"P12", "obstacle de nuit, lumière basse", p12_sombre},
  {"P13", "obstacle jusqu'au matin", p13},
  {"P14", "basse collée pendant une alerte", p14},
  {"P15", "ouverture bloquée le matin", p15},
  {"P16", "haute muette", p16},
  {"P17", "fin de course puis horloge", p17_capteur_puis_horloge},
  {"P17", "horloge puis fin de course", p17_horloge_puis_capteur},
  {"P18", "obstacle de nuit, appui de 1,5 s", p18},
  {"P19", "ouverte à la main la nuit", p19},
  {"P20", "obstacle le soir, essais à la lumière", p20},
  {"P21", "délai de fermeture de 30 s", p21},
  {"P22", "essai 5 s avant l'ouverture", p22_5},
  {"P22", "essai 20 s avant l'ouverture", p22_20},
  {"P22", "essai 40 s avant l'ouverture", p22_40},
  {"P22", "essai 58 s avant l'ouverture", p22_58},
  {"P23", "basse active 0,3 s pendant la descente", p23},
  {"P24", "appui bref, basse collée", p24},
  {"P25", "haute collée, porte ouverte", p25},
  {"P26", "temporisation à cheval sur 23 h", p26},
  {"H0", "collage acquitté, deux contacts actifs", h0_contacts},
  {"H0", "collage acquitté, basse vérifiée", h0_verification},
  {"H1", "bascules de 2025 à 2099", h1},
  {"H2", "ouverture un 1er juillet", h2_juillet},
  {"H2", "ouverture un 1er décembre", h2_decembre},
  {"H3", "nuit du passage à l'heure d'été", h3_mars},
  {"H3", "nuit du passage à l'heure d'hiver", h3_octobre},
  {"H4", "démarrage d'été à 23 h 30", h4},
  {"H5", "quinze réglages sans tourner", h5},
  {"H6", "réglage d'une heure d'été", h6_ete},
  {"H6", "réglage juste après minuit", h6_minuit},
  {"H6", "heure inexistante de mars", h6_mars},
  {"H7", "31 février 2028", h7_2028},
  {"H7", "31 février 2027", h7_2027},
  {"H8", "abandon après 30 s", h8},
  {"H9", "heure perdue : réglage", h9_perdue},
  {"H9", "horloge figée puis réparée : réglage", h9_figee},
  {"H10", "appui de 5,5 s", h10_long},
  {"H10", "appui de 2 s, écran éteint", h10_eteint},
  {"H11", "appui de 2 s, fins de course", h11_fin_de_course},
  {"H11", "appui de 2 s, alerte", h11_alerte},
  {"H12", "année 2031", h12_2031},
  {"H12", "année 2100", h12_2100},
  {"H12", "année 2000", h12_2000},
  {"H13", "16 caractères par ligne", h13},
  {"H14", "heure perdue, sans tourner", h14_temoin},
  {"H14", "erreur d'horloge, sans tourner", h14_erreur},
  {"H15", "passer l'heure d'ouverture", h15_ouvre},
  {"H15", "passer à 23 h 30", h15_ferme},
  {"H15", "heure perdue, régler midi", h15_perdue},
  {"H16", "sans module d'horloge", h16},
  {"M1", "ouverture, haute muette", m1},
  {"M2", "porte bloquée à l'heure maximum", m2},
  {"M3", "courant de démarrage de 450 ms", m3_demarrage},
  {"M3", "pointe de 200 ms", m3_pointe_courte},
  {"M3", "pointe de 500 ms", m3_pointe_longue},
  {"M4", "capteur à 0x8000 : un cycle", m4_cycle},
  {"M4", "capteur à 0x8000 : porte bloquée", m4_bloquee},
  {"M5", "capteur absent puis rebranché", m5},
  {"M6", "capteur perdu pendant une fermeture", m6},
  {"M7", "9 V en marche", m7_9v},
  {"M7", "fil de mesure débranché", m7_fil},
  {"M7", "9 V moteur arrêté seulement", m7_repos},
  {"M10", "courant négatif", m10},
  {"M11", "calibration : vérification, descente, montée", m11_calibration},
  {"M11", "calibration : basse collée", m11_calibration_collee},
  {"M11", "calibration avec de la corde à reprendre", m11_calibration_remontee},
  {"M11", "remontée", m11_remontee},
  {"M11", "redescente avant une erreur", m11_descente},
  {"M11", "relevé de 5 mA", m11_5},
  {"M11", "relevé de 45 mA à 9 V", m11_45},
  {"M11", "relevé de 320 mA", m11_320},
  {"M11", "relevé de 819 mA", m11_819},
  {"M11", "capteur absent, puis alerte acquittée", m11_absent},
  {"M11", "tour de la ligne 1, sans relevé", m11_tour},
  {"M12", "tension après courant", m12_tension_apres_courant},
  {"M12", "courant après tension", m12_courant_apres_tension},
  {"M12", "une erreur reste une erreur", m12_erreur},
  {"M12", "alerte de tension du relevé acquittée", m12_acquittee},
  {"M8", "bus coincé pendant une fermeture", m8_fermeture},
  {"M8", "bus libéré après 3 s", m8_libere},
  {"M8", "bus coincé dès la mise sous tension", m8_demarrage},
  {"M9", "vingt pannes de bus de 1 s", m9_breves},
  {"M9", "panne de bus de 5 min", m9_longue},
  {"M9", "bus lâché pendant une lecture de l'heure", m9_lecture_ratee},
};
const int NOMBRE = sizeof CAS / sizeof CAS[0];

}  // namespace

int main(int argc, char **argv) {
  if (argc > 1) {
    const int i = std::atoi(argv[1]);
    if (i < 0 || i >= NOMBRE) return 2;
    const bool rapide = argc > 2;  // M14
    if (rapide) {
      sim::vitesseMontee = 8.5;
      sim::vitesseDescente = 9.5;
      delaiAuteur = 8;
    }
    alarm(10);  // un essai qui ne finit pas ne bloque pas les autres
    CAS[i].essai();
    std::printf("%s %-3s  %s\n%s", constats.empty() ? "OK   " : "ÉCHEC",
                rapide ? "M14" : CAS[i].critere,
                (std::string(rapide ? std::string(CAS[i].critere) + " " : "") + CAS[i].titre).c_str(),
                constats.c_str());
    return constats.empty() ? 0 : 1;
  }

  int rates = 0, nombre = 0;
  auto lancer = [&](int i, bool rapide) {
    std::fflush(stdout);
    const std::string commande = "\"" + std::string(argv[0]) + "\" " + std::to_string(i) +
                                 (rapide ? " rapide" : "");
    const int statut = std::system(commande.c_str());
    ++nombre;
    if (statut != 0) ++rates;
    // Un cas qui plante n'a rien pu afficher : 256 est la sortie normale en échec.
    if (statut != 0 && statut != 256) {
      std::printf("ÉCHEC %-3s  %s (processus interrompu)\n", CAS[i].critere, CAS[i].titre);
    }
  };
  for (int i = 0; i < NOMBRE; ++i) lancer(i, false);
  // M14 : les cas du brief 0005, porte plus lente, délais à 8 s
  for (int i = 0; i < NOMBRE; ++i) {
    if (CAS[i].critere[0] == 'P') lancer(i, true);
  }
  std::printf("%d cas, %d échec(s)\n", nombre, rates);
  return rates ? 1 : 0;
}
