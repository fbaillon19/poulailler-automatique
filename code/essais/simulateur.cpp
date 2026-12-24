#include "simulateur.h"

#include <Arduino.h>
#include <RTClib.h>
#include <Wire.h>

#include <algorithm>

namespace {

// Broches, d'après les constantes du programme
const int MOTEUR_PIN1 = 7, MOTEUR_PIN2 = 6;
const int FIN_COURSE_HAUT = 8, FIN_COURSE_BAS = 9;
const int ENCODER_SW = 5;
const int LED_COUPURE = 3;

unsigned long temps = 0;
uint32_t debutHorloge = 0;  // secondes Unix à millis() == 0
int sorties[20] = {0};
unsigned long debutMarcheMoteur = 0;
bool horlogeFigee = false;
uint32_t heureFigee = 0;

// Jours depuis le 1970-01-01 (calendrier grégorien)
long joursDepuis1970(int annee, int mois, int jour) {
  annee -= mois <= 2;
  const long ere = annee / 400;
  const unsigned aa = annee - ere * 400;
  const unsigned ja = (153 * (mois > 2 ? mois - 3 : mois + 9) + 2) / 5 + jour - 1;
  const unsigned je = aa * 365 + aa / 4 - aa / 100 + ja;
  return ere * 146097 + static_cast<long>(je) - 719468;
}

// L'année 2000 sert aux essais d'horloge aberrante : 1er janvier.
long jourDeDepart(int annee) {
  // En janvier : l'heure locale y est celle de l'horloge
  return annee == 2000 ? joursDepuis1970(2000, 1, 1) : joursDepuis1970(annee, 1, 15);
}

bool monte() { return sorties[MOTEUR_PIN1] == HIGH && sorties[MOTEUR_PIN2] == LOW; }
bool descend() { return sorties[MOTEUR_PIN1] == LOW && sorties[MOTEUR_PIN2] == HIGH; }

const double CORDE_CM = 80;
double derouleCm = 25;   // corde déroulée ; au-delà de CORDE_CM, enroulée à l'envers
double hauteur = 25;

void avancerPorteAuteur(unsigned long ms) {
  const double s = ms / 1000.0;
  if (monte() || descend()) {
    sim::msMoteur += ms;
    if (!sim::porteBloquee) {
      const double reste = monte() ? (sim::HAUT_CM - hauteur) / sim::vitesseMontee
                                   : hauteur / sim::vitesseDescente;
      if (reste < s) sim::msContreButee += static_cast<unsigned long>((s - reste) * 1000);
      derouleCm += monte() ? -sim::vitesseMontee * s : sim::vitesseDescente * s;
    }
  } else if (derouleCm < 2.5 && !sim::porteBloquee) {
    derouleCm = std::min(2.5, derouleCm + s);  // la porte s'affaisse
  }
  derouleCm = std::max(0.0, std::min(2 * CORDE_CM, derouleCm));
  if (sim::porteBloquee) return;
  const double libre = std::min(derouleCm, 2 * CORDE_CM - derouleCm);
  double nouvelle = std::max(0.0, sim::HAUT_CM - libre);
  if (hauteur >= sim::obstacleCm) nouvelle = std::max(nouvelle, sim::obstacleCm);
  if (descend() && nouvelle > hauteur + 1e-9) sim::msMonteeEnDescente += ms;
  hauteur = nouvelle;
  sim::hauteurMaxCm = std::max(sim::hauteurMaxCm, hauteur);
}

void avancerPorte(unsigned long ms) {
  if (sim::porteAuteur) {
    avancerPorteAuteur(ms);
    return;
  }
  if (!monte() && !descend()) return;
  sim::msMoteur += ms;
  const unsigned long reste = monte() ? sim::COURSE_MS - sim::positionMs : sim::positionMs;
  if (reste < ms) sim::msContreButee += ms - reste;
  if (sim::porteBloquee) return;
  const unsigned long pas = reste < ms ? reste : ms;
  sim::positionMs = monte() ? sim::positionMs + pas : sim::positionMs - pas;
}

}  // namespace

namespace sim {

int lumiere = 800;
int tensionMv = 5000;
bool appui = false;
bool porteBloquee = false;
bool deuxFinsDeCourse = false;
bool hautColle = false;
std::string ecran[2] = {std::string(COLONNES, ' '), std::string(COLONNES, ' ')};
std::set<std::pair<std::string, bool>> vusEnMarche;
bool ecranAllume = false;
bool debordement = false;
unsigned long effacements = 0;
unsigned long octetsEnMarche = 0;
bool ledAllumee() { return sorties[LED_COUPURE] == HIGH; }
bool basColle = false;
bool horlogeAPerduLHeure = false;
bool horlogeAbsente = false;
bool hautMuet = false;
bool basMuet = false;
int32_t positionEncodeur = 0;
unsigned long ecritures = 0;
void reglerDate(int annee, int mois, int jour, int heure, int minute) {
  debutHorloge = joursDepuis1970(annee, mois, jour) * 86400L + heure * 3600L +
                 minute * 60L - temps / 1000;
}
void reparerHorloge() { horlogeFigee = false; }
bool porteAuteur = false;
double obstacleCm = 0;
double hauteurMaxCm = 0;
unsigned long msMonteeEnDescente = 0;
void placerPorte(double cm) {
  hauteur = cm;
  derouleCm = HAUT_CM - cm;
}
double hauteurCm() { return hauteur; }
unsigned long positionMs = COURSE_MS / 2;
unsigned long msMoteur = 0;
unsigned long msContreButee = 0;

void reglerHorloge(int annee, int heure, int minute) {
  debutHorloge = jourDeDepart(annee) * 86400L + heure * 3600L + minute * 60L - temps / 1000;
}

void changerAnnee(int annee) {
  const uint32_t maintenant = debutHorloge + temps / 1000;
  debutHorloge = jourDeDepart(annee) * 86400L + maintenant % 86400 - temps / 1000;
}

void figerHorloge() {
  heureFigee = debutHorloge + temps / 1000;
  horlogeFigee = true;
}

bool moteurEnMarche() { return monte() || descend(); }

bool busCoince = false;
int lecturesRatees = 0;
bool capteurPresent = true;
bool capteurFou = false;
int courantMa = 300;
int courantBlocageMa = 2500;
unsigned long dureeDemarrageMs = 150;
bool forceSiBloque = false;
int tension12Mv = 12100;
int tension12ReposMv = 12100;
double vitesseMontee = 12.5;
double vitesseDescente = HAUT_CM / 3;

}  // namespace sim

namespace {

uint32_t delaiBusUs = 0;   // délai de garde posé par le programme ; 0 : aucun
bool temoinBus = false;
uint8_t destinataire = 0;
uint8_t emis[3];
int nombreEmis = 0;
uint8_t registreIna = 0;
uint16_t configurationIna = 0x4127;  // valeur à la mise sous tension
uint8_t recu[2];
int rang = 0;

// Le courant que prend le moteur à cet instant, mA
int courantMoteur() {
  if (!monte() && !descend()) return 0;
  const bool enHaut = sim::porteAuteur ? hauteur >= sim::HAUT_CM - 0.001
                                       : sim::positionMs >= sim::COURSE_MS;
  const bool force = temps - debutMarcheMoteur < sim::dureeDemarrageMs ||
                     (sim::forceSiBloque && (sim::porteBloquee || (monte() && enHaut)));
  if (!force) return sim::courantMa;
  return sim::courantMa < 0 ? -sim::courantBlocageMa : sim::courantBlocageMa;
}

// Registres de l'INA226 : 25 µA et 1,25 mV par pas
uint16_t registre(uint8_t adresse) {
  if (adresse == 0x00) return configurationIna;
  if (sim::capteurFou) return 0x8000;
  if (adresse == 0x01) {
    const long pas = std::max(-32768L, std::min(32767L, courantMoteur() * 40L));
    return static_cast<uint16_t>(pas);
  }
  const int mv = monte() || descend() ? sim::tension12Mv : sim::tension12ReposMv;
  return static_cast<uint16_t>(mv * 4L / 5);
}

}  // namespace

namespace sim {

// Sans délai de garde, un bus coincé arrête le programme : on le figure par un
// échange de dix minutes, moteur laissé tel quel.
bool echange() {
  if (!busCoince) return true;
  delay(delaiBusUs ? delaiBusUs / 1000 : 600000);
  temoinBus = true;
  return false;
}

uint32_t heureHorloge() { return horlogeFigee ? heureFigee : debutHorloge + temps / 1000; }

}  // namespace sim

TwoWire Wire;

void TwoWire::setWireTimeout(uint32_t microsecondes, bool) { delaiBusUs = microsecondes; }
bool TwoWire::getWireTimeoutFlag() { return temoinBus; }
void TwoWire::clearWireTimeoutFlag() { temoinBus = false; }
void TwoWire::beginTransmission(uint8_t adresse) {
  destinataire = adresse;
  nombreEmis = 0;
}
void TwoWire::write(uint8_t octet) {
  if (nombreEmis < 3) emis[nombreEmis++] = octet;
}
// 0 : acquitté ; 2 : personne à cette adresse ; 5 : délai dépassé
uint8_t TwoWire::endTransmission() {
  if (!sim::echange()) return 5;
  if (destinataire == 0x68) return sim::horlogeAbsente ? 2 : 0;
  if (destinataire != 0x40 || !sim::capteurPresent) return 2;
  if (nombreEmis >= 1) registreIna = emis[0];
  if (nombreEmis == 3 && registreIna == 0x00) configurationIna = emis[1] << 8 | emis[2];
  return 0;
}
uint8_t TwoWire::requestFrom(uint8_t adresse, uint8_t) {
  if (!sim::echange() || adresse != 0x40 || !sim::capteurPresent) return 0;
  const uint16_t valeur = registre(registreIna);
  recu[0] = valeur >> 8;
  recu[1] = valeur & 0xFF;
  rang = 0;
  return 2;
}
int TwoWire::read() { return rang < 2 ? recu[rang++] : -1; }

void pinMode(int, int) {}
void digitalWrite(int broche, int valeur) {
  const bool enMarche = monte() || descend();
  sorties[broche] = valeur;
  if (!enMarche && (monte() || descend())) debutMarcheMoteur = temps;
}

int digitalRead(int broche) {
  switch (broche) {
    case FIN_COURSE_HAUT:
      if (sim::deuxFinsDeCourse || sim::hautColle) return LOW;
      if (sim::hautMuet) return HIGH;
      return (sim::porteAuteur ? hauteur >= sim::HAUT_CM - 0.001
                               : sim::positionMs >= sim::COURSE_MS) ? LOW : HIGH;
    case FIN_COURSE_BAS:
      if (sim::deuxFinsDeCourse || sim::basColle) return LOW;
      if (sim::basMuet) return HIGH;
      return (sim::porteAuteur ? hauteur <= 0.001 : sim::positionMs == 0) ? LOW : HIGH;
    case ENCODER_SW:
      return sim::appui ? LOW : HIGH;
    default:
      return sorties[broche];
  }
}

int analogRead(int) { return sim::lumiere; }

// readVcc() calcule 1125300 / mesure
int lireADC(bool octetHaut) {
  const int mesure = 1125300L / sim::tensionMv;
  return octetHaut ? mesure >> 8 : mesure & 0xFF;
}

unsigned long millis() { return temps; }

void delay(unsigned long ms) {
  if (monte() || descend()) sim::vusEnMarche.insert({sim::ecran[1], monte()});
  avancerPorte(ms);
  temps += ms;
}

namespace {

struct Jour { int annee, mois, jour; };

Jour dateDe(uint32_t secondes) {
  long z = secondes / 86400 + 719468;
  const long ere = z / 146097;
  const unsigned je = z - ere * 146097;
  const unsigned aa = (je - je / 1460 + je / 36524 - je / 146096) / 365;
  const unsigned ja = je - (365 * aa + aa / 4 - aa / 100);
  const unsigned mp = (5 * ja + 2) / 153;
  const int mois = mp < 10 ? mp + 3 : mp - 9;
  return {static_cast<int>(aa + ere * 400) + (mois <= 2), mois,
          static_cast<int>(ja - (153 * mp + 2) / 5 + 1)};
}

}  // namespace

DateTime::DateTime(uint16_t annee, uint8_t mois, uint8_t jour, uint8_t heure,
                   uint8_t minute, uint8_t seconde)
    : s(joursDepuis1970(annee, mois, jour) * 86400L + heure * 3600L + minute * 60L + seconde) {}
uint16_t DateTime::year() const { return dateDe(s).annee; }
uint8_t DateTime::month() const { return dateDe(s).mois; }
uint8_t DateTime::day() const { return dateDe(s).jour; }

void RTC_DS3231::adjust(const DateTime &date) {
  if (!sim::echange()) return;
  debutHorloge = date.unixtime() - temps / 1000;
  sim::horlogeAPerduLHeure = false;
  ++sim::ecritures;
}

bool RTC_DS3231::begin() { return sim::echange() && !sim::horlogeAbsente; }
bool RTC_DS3231::lostPower() { return sim::echange() && sim::horlogeAPerduLHeure; }
// Comme RTClib, qui ne regarde pas si l'échange a réussi : un bus coincé rend
// une heure fausse.
DateTime RTC_DS3231::now() {
  if (sim::lecturesRatees > 0) {  // l'horloge a répondu, puis le bus lâche
    --sim::lecturesRatees;
    temoinBus = true;
    return DateTime(2165, 1, 1);
  }
  if (!sim::echange()) return DateTime(2165, 1, 1);
  return DateTime(sim::heureHorloge());
}
