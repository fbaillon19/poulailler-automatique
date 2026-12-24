/*
 * ============================================================================
 * POULAILLER AUTOMATIQUE v1.6.0 - Version production terrain
 * ============================================================================
 * 
 * Description: Système automatisé de porte de poulailler avec interface
 *              encodeur rotatif et gestion d'erreurs complète
 * 
 * Auteur / Author: Frédéric BAILLON
 * Version: 1.6.0
 * Date: Décembre 2026
 * Licence / License: MIT
 * 
 * ============================================================================
 * NOUVEAUTÉS v1.6.0:
 * ============================================================================
 * 
 * - Capteur de courant INA226 : le moteur qui force s'arrête
 * - Courant et tension du moteur à l'écran
 * - Un bus I2C coincé n'arrête plus le programme
 * 
 * ============================================================================
 * NOUVEAUTÉS v1.5.0:
 * ============================================================================
 * 
 * - Date et heure réglables au bouton
 * - Heure d'été automatique ; l'horloge garde l'heure d'hiver
 * - Une fin de course en panne ou un obstacle ne laissent plus la porte
 *   ouverte la nuit ; une horloge en panne non plus
 * 
 * ============================================================================
 * NOUVEAUTÉS v1.4.0:
 * ============================================================================
 * 
 * INTERFACE:
 * - Appui long réduit à 1.5s (au lieu de 3s)
 * - Navigation modes par appui BREF (au lieu d'appui long)
 * - Affichage luminosité en temps réel (alterne avec heure toutes les 3s)
 * - Acquittement erreur par appui TRÈS long (5s)
 * 
 * NOUVEAUX RÉGLAGES:
 * - Heure d'ouverture paramétrable (6h-9h, heure + minutes)
 * - Heure minimum fermeture (15h-17h, ne jamais fermer avant)
 * - Heure fermeture de secours (heure + minutes)
 * - Temporisation fermeture paramétrable (10-30 minutes)
 * - Seuil par défaut abaissé à 100 (au lieu de 300)
 * 
 * GESTION D'ERREURS:
 * - Calibration porte au démarrage (fermeture puis ouverture ; la porte reste
 *   fermée pendant les heures de nuit ou si l'heure n'est pas fiable)
 * - Détection capteurs fin de course incohérents
 * - Détection capteur luminosité HS (valeurs extrêmes)
 * - Détection RTC aberrant ou figé
 * - Détection tension alimentation faible
 * - LED clignotement différencié (200ms=critique, 1s=alerte)
 * - Arrêt automatique en cas d'erreur critique
 * 
 * ============================================================================
 * BIBLIOTHÈQUES REQUISES:
 * ============================================================================
 * 
 * - RTClib (Adafruit)
 * - LiquidCrystal_I2C
 * - Encoder (Paul Stoffregen)
 * 
 * ============================================================================
 */

#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>
#include "rotary_encoder.h"

// ============================================================================
// CONFIGURATION DES BROCHES / PIN CONFIGURATION
// ============================================================================
const int MOTEUR_PIN1 = 7;
const int MOTEUR_PIN2 = 6;
const int CAPTEUR_LUMIERE = A0;
const int FIN_COURSE_HAUT = 8;
const int FIN_COURSE_BAS = 9;
const int LED_COUPURE = 3;

// Bus I2C
const uint8_t ADRESSE_HORLOGE = 0x68;
const uint32_t DELAI_BUS_US = 3000;    // au-delà, un échange est abandonné

// Capteur de courant INA226, dans le 12 V du module moteur, mesuré sur 0,1 ohm
const uint8_t ADRESSE_INA = 0x40;
const uint8_t INA_CONFIGURATION = 0x00;
const uint8_t INA_COURANT = 0x01;
const uint8_t INA_TENSION = 0x02;
const uint16_t INA_REGLAGE = 0x4527;   // moyenne de 16 mesures
const unsigned long DELAI_DEMARRAGE_MOTEUR = 500;  // courant de démarrage
const unsigned long PERIODE_MESURE = 40;
const int COURANT_FORCE_MA = 800;      // juste sous la saturation du capteur
const unsigned long DUREE_FORCE = 300;
const int COURANT_MAX_MA = 819;        // saturation
const long TENSION_MIN_MV = 10500;
const uint8_t ARRETS_FORCE_MAX = 2;    // ensuite, le courant est ignoré

// ============================================================================
// CONSTANTES / CONSTANTS
// ============================================================================
const unsigned long TIMEOUT_REGLAGE = 30000;   // 30s timeout réglage
const unsigned long INTERVAL_AFFICHAGE_MINUTE = 60000; // 1 min réveil LCD
const unsigned long TIMEOUT_LCD = 30000;       // 30s avant extinction LCD
const unsigned long INTERVALLE_RAFRAICHISSEMENT_LCD = 200; // 200ms rafraîchissement
const unsigned long DELAI_CONTRADICTION = 30000;   // fin de course contre la position
const unsigned long DELAI_RELECTURE_BAS = 1000;    // une poule sur la fin de course
const unsigned long DELAI_REESSAI_NUIT = 600000;   // 10 min après un mouvement
const unsigned long DUREE_OUVERTURE_DUE = 3600000; // 1 h
const unsigned long DELAI_HAUT_LIBERE = 1000;      // au-delà, la porte remonte

// Adresses EEPROM
const int HEURE_OUVERTURE_ADDR = 0;         // Heure ouverture
const int MINUTE_OUVERTURE_ADDR = 1;        // Minute ouverture
const int HEURE_MIN_FERMETURE_ADDR = 2;     // Heure minimum fermeture
const int MINUTE_MIN_FERMETURE_ADDR = 3;    // Minute minimum fermeture
const int HEURE_MAX_FERMETURE_ADDR = 4;     // Heure fermeture secours
const int MINUTE_MAX_FERMETURE_ADDR = 5;    // Minute fermeture secours
const int SEUIL_EEPROM_ADDR = 6;            // Seuil luminosité (2 bytes)
const int TEMPO_FERMETURE_ADDR = 8;         // Temporisation fermeture (minutes)
const int TIMEOUT_OUVERTURE_ADDR = 9;       // Timeout ouverture (secondes)
const int TIMEOUT_FERMETURE_ADDR = 10;      // Timeout fermeture (secondes)

// Valeurs par défaut
const int HEURE_OUVERTURE_DEFAULT = 7;
const int MINUTE_OUVERTURE_DEFAULT = 0;
const int HEURE_MIN_FERMETURE_DEFAULT = 16;
const int MINUTE_MIN_FERMETURE_DEFAULT = 0;
const int HEURE_MAX_FERMETURE_DEFAULT = 23;
const int MINUTE_MAX_FERMETURE_DEFAULT = 0;
const int SEUIL_DEFAULT = 100;              // Abaissé de 300 à 100
const int TEMPO_FERMETURE_DEFAULT = 10;     // 10 minutes
const int TIMEOUT_OUVERTURE_DEFAULT = 15;   // 15 secondes
const int TIMEOUT_FERMETURE_DEFAULT = 30;   // 30 secondes

// ============================================================================
// TYPES D'ERREURS / ERROR TYPES
// ============================================================================
enum TypeErreur : uint8_t {
  AUCUNE_ERREUR = 0,
  
  // CRITIQUES (arrêt complet automatique)
  ERREUR_CAPTEURS_INCOHERENTS = 1,
  ERREUR_CAPTEUR_FIN_COURSE_HS = 2,
  ERREUR_RTC_ABERRANT = 3,
  ERREUR_RTC_FIGE = 4,
  
  // ALERTES (fonctionnement dégradé)
  ALERTE_CAPTEUR_LUMIERE = 10,
  ALERTE_TENSION_FAIBLE = 11,
  ALERTE_CAPTEUR_COURANT = 12
};

// ============================================================================
// VARIABLES GLOBALES / GLOBAL VARIABLES
// ============================================================================
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);

bool porteOuverte = false;
unsigned long dernierTempsLED = 0;
bool etatLED = false;
bool coupureCourant = false;
unsigned long dernierTimeCheck = 0;

// Paramètres configurables
int heureOuverture = HEURE_OUVERTURE_DEFAULT;
int minuteOuverture = MINUTE_OUVERTURE_DEFAULT;
int heureMinFermeture = HEURE_MIN_FERMETURE_DEFAULT;
int minuteMinFermeture = MINUTE_MIN_FERMETURE_DEFAULT;
int heureMaxFermeture = HEURE_MAX_FERMETURE_DEFAULT;
int minuteMaxFermeture = MINUTE_MAX_FERMETURE_DEFAULT;
int seuilLumiere = SEUIL_DEFAULT;
int tempoFermetureMinutes = TEMPO_FERMETURE_DEFAULT;
int timeoutOuverture = TIMEOUT_OUVERTURE_DEFAULT;
int timeoutFermeture = TIMEOUT_FERMETURE_DEFAULT;

// Temporisation fermeture
unsigned long debutLumiereFaible = 0;
bool lumiereFaibleDetectee = false;

// Modes de réglage
ModeReglage modeActuel = MODE_NORMAL;
unsigned long debutModeReglage = 0;
bool clignotement = false;
unsigned long dernierClignotement = 0;

// Gestion LCD
bool lcdAllume = true;
unsigned long dernierAllumageMinute = 0;
unsigned long derniereActivite = 0;
unsigned long dernierRafraichissementLCD = 0;

// États porte
// porteOuverte : vrai dès que la porte n'est plus certainement fermée. Vrai au
// début d'une ouverture et de la calibration, faux quand la basse est atteinte.
EtatPorte etatActuel = ARRET;
unsigned long debutMouvementPorte = 0;
bool relectureBas = false;            // moteur arrêté, la basse va être relue
unsigned long debutRelectureBas = 0;
unsigned long finDernierMouvement = 0;

// Corde. Une fermeture bloquée continue de la dérouler : la durée de ce
// mouvement est retenue, et la fermeture suivante la reprend en remontant.
unsigned long cordeARattraper = 0;     // ms
bool dernierMouvementFermeture = false;
bool hautAuDepart = false;             // haute active au lancement du mouvement
bool basAuDepart = false;
bool hautLibere = false;               // haute libérée depuis le lancement
unsigned long instantHautLibere = 0;

// L'ouverture du matin reste due tant qu'elle n'a pas pu être tentée
bool ouvertureDue = false;
bool heureOuvertureVue = false;
unsigned long debutOuvertureDue = 0;

// Capteur de courant : la marche en cours, puis le relevé de la dernière
bool capteurPresent = false;
unsigned long debutMarche = 0;
unsigned long derniereMesure = 0;
bool marcheMesuree = false;
int courantMarche = 0;                 // le plus fort, mA
long tensionMarche = 0;                // la plus basse, mV
bool releveValide = false;
int releveCourant = 0;
long releveTension = 0;

// Le moteur qui force
bool courantFort = false;              // à COURANT_FORCE_MA ou plus
unsigned long debutCourantFort = 0;
bool calibrationEnCours = false;
uint8_t arretsForce = 0;               // ouvertures et fermetures de suite
bool arretParForce = false;            // cause du dernier obstacle

// Gestion erreurs
TypeErreur erreurActuelle = AUCUNE_ERREUR;
bool modeAutomatiqueActif = true;
// Erreur de fins de course née d'une contradiction : elle se lève seule
bool erreurSeLeveSeule = false;

// Réglage de la date et de l'heure, en heure locale
int regleJour = 1;
int regleMois = 1;
int regleAnnee = 2027;
int regleHeure = 12;
int regleMinute = 0;
bool dateTournee = false;             // une des cinq valeurs a été tournée
bool heureTournee = false;
bool heureFiableALEntree = false;

// Ligne 1 sans code : l'heure, la luminosité, le relevé du moteur
uint8_t pageLigne1 = 0;
unsigned long dernierAlternanceLCD = 0;

// Vérification RTC
DateTime derniere_datetime_rtc;
unsigned long derniere_verification_rtc = 0;
bool rtc_verification_initialisee = false;
bool horlogeAbsente = false;          // rtc.begin() a échoué au démarrage
// Le dernier échange avec l'horloge ou le capteur de courant a dépassé le délai
bool dernierEchangeDepasse = false;

// Horloge en panne : la lumière seule ferme la porte
unsigned long debutNuitSansHorloge = 0;
bool nuitSansHorloge = false;

// ============================================================================
// FONCTION LECTURE TENSION / VCC READING FUNCTION
// ============================================================================
long readVcc() {
  long result;
  ADMUX = _BV(REFS0) | _BV(MUX3) | _BV(MUX2) | _BV(MUX1);
  delay(2);
  ADCSRA |= _BV(ADSC);
  while (bit_is_set(ADCSRA, ADSC));
  result = ADCL;
  result |= ADCH << 8;
  result = 1125300L / result;
  return result;
}

// ============================================================================
// HEURE / TIME
// ============================================================================
// L'horloge garde l'heure d'hiver (UTC + 1) toute l'année. Tout ce qui décide ou
// affiche prend l'heure locale ; la surveillance de l'horloge, l'heure brute.
bool anneeRTCValide(int annee) {
  return annee >= 2025 && annee <= 2099;
}

// L'été va du dernier dimanche de mars à 2 h au dernier dimanche d'octobre à
// 2 h, ces deux heures étant lues en heure d'hiver.
bool heureEte(const DateTime &hiver) {
  uint8_t mois = hiver.month();
  if (mois < 3 || mois > 10) return false;
  if (mois > 3 && mois < 10) return true;
  
  // Mars et octobre ont 31 jours ; dayOfTheWeek() vaut 0 le dimanche
  uint8_t dernierDimanche = 31 - DateTime(hiver.year(), mois, 31).dayOfTheWeek();
  bool apres = hiver.day() > dernierDimanche ||
               (hiver.day() == dernierDimanche && hiver.hour() >= 2);
  return mois == 3 ? apres : !apres;
}

// Toutes les lectures de l'heure passent ici. Si le bus ne répond pas, rend la
// dernière heure lue, ou le 1er janvier 2000 si aucune ne l'a été : une panne
// brève ne se voit pas, une panne qui dure fait une horloge figée.
DateTime lireHorloge() {
  static DateTime derniere(2000, 1, 1);
  Wire.clearWireTimeoutFlag();
  Wire.beginTransmission(ADRESSE_HORLOGE);
  if (Wire.endTransmission() == 0) {
    DateTime lue = rtc.now();
    if (!Wire.getWireTimeoutFlag()) derniere = lue;
  }
  dernierEchangeDepasse = Wire.getWireTimeoutFlag();
  return derniere;
}

DateTime heureLocale() {
  DateTime maintenant = lireHorloge();
  if (heureEte(maintenant)) {
    return DateTime(maintenant.unixtime() + 3600);
  }
  return maintenant;
}

// De l'heure maximum de fermeture à l'heure d'ouverture, à la minute. Si les
// deux sont égales, il n'y a pas d'heures de nuit.
bool heuresDeNuit(int heure, int minute) {
  int t = heure * 60 + minute;
  int fermeture = heureMaxFermeture * 60 + minuteMaxFermeture;
  int ouverture = heureOuverture * 60 + minuteOuverture;
  
  if (fermeture > ouverture) {
    return t >= fermeture || t < ouverture;
  }
  return t >= fermeture && t < ouverture;
}

// L'heure n'est pas fiable si l'horloge a perdu son alimentation, si son année
// est aberrante, ou si elle vient d'être trouvée figée.
bool heureFiable(DateTime maintenant, bool horlogeFigee) {
  return !horlogeAbsente && !horlogeFigee && !rtc.lostPower() &&
         anneeRTCValide(maintenant.year());
}

// ============================================================================
// CAPTEUR DE COURANT / CURRENT SENSOR
// ============================================================================
// Octet de poids fort en premier
bool lireCapteur(uint8_t registre, uint16_t &valeur) {
  Wire.clearWireTimeoutFlag();
  Wire.beginTransmission(ADRESSE_INA);
  Wire.write(registre);
  bool lu = Wire.endTransmission() == 0 &&
            Wire.requestFrom(ADRESSE_INA, (uint8_t)2) == 2;
  if (lu) {
    uint8_t fort = Wire.read();
    uint8_t faible = Wire.read();
    valeur = (uint16_t)((uint16_t)fort << 8) | faible;
  }
  dernierEchangeDepasse = Wire.getWireTimeoutFlag();
  return lu && !dernierEchangeDepasse;
}

// Configure le capteur et relit : faux s'il ne répond pas comme attendu
bool configurerCapteur() {
  Wire.clearWireTimeoutFlag();
  Wire.beginTransmission(ADRESSE_INA);
  Wire.write(INA_CONFIGURATION);
  Wire.write((uint8_t)(INA_REGLAGE >> 8));
  Wire.write((uint8_t)(INA_REGLAGE & 0xFF));
  bool ecrit = Wire.endTransmission() == 0;
  dernierEchangeDepasse = Wire.getWireTimeoutFlag();
  uint16_t relu = 0;
  return ecrit && lireCapteur(INA_CONFIGURATION, relu) && relu == INA_REGLAGE;
}

// À chaque mise en marche. Sans capteur, le mouvement se fait quand même, sous
// la garde des fins de course et du délai maximal.
void preparerMesure() {
  capteurPresent = configurerCapteur();
  if (!capteurPresent) {
    if (erreurActuelle == AUCUNE_ERREUR) {
      Serial.println(F("ALERTE: capteur de courant absent"));
      erreurActuelle = ALERTE_CAPTEUR_COURANT;
    }
  } else if (erreurActuelle == ALERTE_CAPTEUR_COURANT) {
    erreurActuelle = AUCUNE_ERREUR;
  }
  debutMarche = millis();
  derniereMesure = debutMarche;
  marcheMesuree = false;
  courantFort = false;
}

// Une mesure, toutes les 40 ms au plus, moteur en marche
void mesurerMoteur() {
  if (!capteurPresent || millis() - debutMarche < DELAI_DEMARRAGE_MOTEUR ||
      millis() - derniereMesure < PERIODE_MESURE) {
    return;
  }
  derniereMesure = millis();
  uint16_t brutCourant = 0;
  uint16_t brutTension = 0;
  if (!lireCapteur(INA_COURANT, brutCourant) ||
      !lireCapteur(INA_TENSION, brutTension)) {
    courantFort = false;
    return;
  }
  
  // Un int n'a que 16 bits : calculer sur 32
  int32_t courant = (int16_t)brutCourant;
  if (courant < 0) courant = -courant;
  courant /= 40;
  if (courant > COURANT_MAX_MA) courant = COURANT_MAX_MA;
  int32_t tension = (int32_t)brutTension * 5 / 4;
  
  if (!marcheMesuree || courant > courantMarche) courantMarche = courant;
  if (!marcheMesuree || tension < tensionMarche) tensionMarche = tension;
  marcheMesuree = true;
  
  if (courant < COURANT_FORCE_MA) {
    courantFort = false;
  } else if (!courantFort) {
    courantFort = true;
    debutCourantFort = millis();
  }
}

// Vrai si le courant doit arrêter le moteur. Il est ignoré pendant la
// calibration et après deux arrêts de suite : un capteur qui ment ne doit pas
// laisser les poules dehors.
bool moteurForce() {
  return courantFort && millis() - debutCourantFort >= DUREE_FORCE &&
         !calibrationEnCours && arretsForce < ARRETS_FORCE_MAX;
}

// À l'arrêt : le relevé de la marche, une seule fois. Une marche sans mesure
// garde le précédent.
void publierReleve() {
  courantFort = false;
  if (!marcheMesuree) {
    return;
  }
  marcheMesuree = false;
  releveValide = true;
  releveCourant = courantMarche;
  releveTension = tensionMarche;
  if (releveTension < TENSION_MIN_MV &&
      (erreurActuelle == AUCUNE_ERREUR ||
       erreurActuelle == ALERTE_CAPTEUR_COURANT)) {
    Serial.print(F("ALERTE: Tension du moteur faible ("));
    Serial.print(releveTension);
    Serial.println(F("mV)"));
    erreurActuelle = ALERTE_TENSION_FAIBLE;
  }
}

// ============================================================================
// RÉGLAGE DE LA DATE ET DE L'HEURE / DATE AND TIME SETTINGS
// ============================================================================
bool erreurHorloge() {
  return erreurActuelle == ERREUR_RTC_ABERRANT ||
         erreurActuelle == ERREUR_RTC_FIGE;
}

bool reglageDateEnCours() {
  return modeActuel >= MODE_REGLAGE_JOUR;
}

int longueurMois(int mois, int annee) {
  if (mois == 2) return annee % 4 == 0 ? 29 : 28;  // exact de 2025 à 2099
  return (mois == 4 || mois == 6 || mois == 9 || mois == 11) ? 30 : 31;
}

// Un jour trop grand pour le mois vaut le dernier : on le garde tel quel tant
// que le mois et l'année peuvent encore changer.
int jourRegle() {
  int longueur = longueurMois(regleMois, regleAnnee);
  return regleJour < longueur ? regleJour : longueur;
}

void entrerReglagesDate() {
  DateTime maintenant = heureLocale();
  heureFiableALEntree = heureFiable(maintenant, erreurActuelle == ERREUR_RTC_FIGE);
  if (heureFiableALEntree) {
    regleJour = maintenant.day();
    regleMois = maintenant.month();
    regleAnnee = maintenant.year();
    regleHeure = maintenant.hour();
    regleMinute = maintenant.minute();
  } else {
    regleJour = 1;
    regleMois = 1;
    regleAnnee = 2027;
    regleHeure = 12;
    regleMinute = 0;
  }
  dateTournee = false;
  heureTournee = false;
  modeActuel = MODE_REGLAGE_JOUR;
  debutModeReglage = millis();
  derniereActivite = millis();
  dernierRafraichissementLCD = 0;
  lcd.clear();
}

// Ajoute la direction et reboucle entre 0 et nombre - 1
int enBoucle(int valeur, int direction, int nombre) {
  return (valeur + direction + nombre) % nombre;
}

void tournerDate(int direction) {
  dateTournee = true;
  switch (modeActuel) {
    case MODE_REGLAGE_JOUR:
      regleJour = constrain(jourRegle() + direction, 1,
                            longueurMois(regleMois, regleAnnee));
      break;
    case MODE_REGLAGE_MOIS:
      regleMois = enBoucle(regleMois - 1, direction, 12) + 1;
      break;
    case MODE_REGLAGE_ANNEE:
      regleAnnee = constrain(regleAnnee + direction, 2026, 2099);
      break;
    case MODE_REGLAGE_HEURE:
      regleHeure = enBoucle(regleHeure, direction, 24);
      heureTournee = true;
      break;
    case MODE_REGLAGE_MINUTE:
      regleMinute = enBoucle(regleMinute, direction, 60);
      break;
    default:
      break;
  }
}

// L'heure d'hiver d'une heure locale. L'heure répétée d'octobre se lit comme
// l'heure d'hiver, l'heure inexistante de mars aussi : l'été n'est retenu que si
// les deux lectures tombent en été.
DateTime heureHiver(const DateTime &locale) {
  DateTime ete(locale.unixtime() - 3600);
  return (heureEte(locale) && heureEte(ete)) ? ete : locale;
}

// Sortie du dernier réglage. L'horloge n'est écrite que si quelque chose a été
// tourné, et l'heure elle-même si elle n'était pas fiable.
void terminerReglagesDate() {
  bool ecrire = dateTournee && (heureFiableALEntree || heureTournee);
  DateTime locale(regleAnnee, regleMois, jourRegle(), regleHeure, regleMinute, 0);
  modeActuel = MODE_NORMAL;
  lcd.clear();
  
  if (ecrire) {
    rtc.adjust(heureHiver(locale));
    Serial.println(F("Horloge réglée"));
    coupureCourant = false;
    rtc_verification_initialisee = false;
    derniere_verification_rtc = millis();
    if (erreurHorloge()) {
      erreurActuelle = AUCUNE_ERREUR;
      modeAutomatiqueActif = true;
    }
    ouvertureDue = false;
    lumiereFaibleDetectee = false;
    debutLumiereFaible = 0;
    nuitSansHorloge = false;
  }
  
  if (!erreurEnCours()) {
    eteindreLCD();
    if (ecrire && !porteOuverte && !porteEnMouvement() &&
        !heuresDeNuit(locale.hour(), locale.minute())) {
      ouvrirPorte();
    }
  }
}

// Deux chiffres, ou deux espaces pendant que le champ clignote
void afficherChamp(int valeur, bool cache) {
  if (cache) {
    lcd.print(F("  "));
    return;
  }
  if (valeur < 10) lcd.print("0");
  lcd.print(valeur);
}

void afficherReglageDate() {
  lcd.setCursor(0, 0);
  if (modeActuel <= MODE_REGLAGE_ANNEE) {
    lcd.print(F("Date: "));
    afficherChamp(jourRegle(), modeActuel == MODE_REGLAGE_JOUR && clignotement);
    lcd.print("/");
    afficherChamp(regleMois, modeActuel == MODE_REGLAGE_MOIS && clignotement);
    lcd.print("/");
    if (modeActuel == MODE_REGLAGE_ANNEE && clignotement) {
      lcd.print(F("    "));
    } else {
      lcd.print(regleAnnee);
    }
  } else {
    lcd.print(F("Heure: "));
    afficherChamp(regleHeure, modeActuel == MODE_REGLAGE_HEURE && clignotement);
    lcd.print(":");
    afficherChamp(regleMinute, modeActuel == MODE_REGLAGE_MINUTE && clignotement);
    lcd.print(F("    "));
  }
  
  lcd.setCursor(0, 1);
  if (modeActuel == MODE_REGLAGE_JOUR) lcd.print(F("Regler le jour  "));
  else if (modeActuel == MODE_REGLAGE_MOIS) lcd.print(F("Regler le mois  "));
  else if (modeActuel == MODE_REGLAGE_ANNEE) lcd.print(F("Regler l'annee  "));
  else if (modeActuel == MODE_REGLAGE_HEURE) lcd.print(F("Regler l'heure  "));
  else lcd.print(F("Regler minutes  "));
}

// ============================================================================
// CALIBRATION PORTE AU DÉMARRAGE / STARTUP DOOR CALIBRATION
// ============================================================================
bool porteEnMouvement() {
  return etatActuel == OUVERTURE || etatActuel == FERMETURE ||
         etatActuel == REMONTEE;
}

// Attend la fin du mouvement lancé, surveillé comme depuis loop().
void attendreFinMouvement() {
  calibrationEnCours = true;
  EtatPorte montre = ARRET;  // le mouvement écrit sur la ligne 2
  while (porteEnMouvement()) {
    gererMouvementPorte();
    if (porteEnMouvement() && etatActuel != montre && !ecranSuspendu()) {
      montre = etatActuel;
      afficherMouvement();
    }
    delay(10);
  }
  calibrationEnCours = false;
}

// La basse seule est active : dit-elle vrai ? Monter jusqu'à ce qu'elle se
// libère. Sinon, elle est collée : la porte revient où elle était, et l'erreur
// se lève. Retourne true si elle disait vrai.
bool verifierBasse() {
  Serial.println(F("Vérification du capteur BAS..."));
  lcd.setCursor(0, 1);
  lcd.print(F("Verif. capteur  "));
  lancerMoteur(true);
  unsigned long debut = millis();
  while (digitalRead(FIN_COURSE_BAS) == LOW &&
         digitalRead(FIN_COURSE_HAUT) == HIGH &&
         millis() - debut <= (unsigned long)timeoutOuverture * 1000) {
    delay(10);
  }
  unsigned long montee = millis() - debut;
  arreterMoteur();
  
  if (digitalRead(FIN_COURSE_BAS) == HIGH) {
    return true;
  }
  redescendreEtSignaler(montee);
  return false;
}

// Redescend autant de temps qu'on est monté, au plus le délai maximal de
// fermeture, puis lève l'erreur : la basse est collée.
void redescendreEtSignaler(unsigned long montee) {
  unsigned long maximum = (unsigned long)timeoutFermeture * 1000;
  unsigned long duree = montee < maximum ? montee : maximum;
  lcd.setCursor(0, 1);
  lcd.print(F("Descente...     "));
  lancerMoteur(false);
  unsigned long debut = millis();
  while (millis() - debut < duree) {
    delay(10);
  }
  arreterMoteur();
  Serial.println(F("ERREUR: Capteur BAS collé!"));
  leverErreurFinDeCourse();
  erreurSeLeveSeule = true;  // le gel finit par lâcher
}

// Appelée au démarrage, et après l'acquittement d'une erreur quand les fins de
// course ne disent pas où est la porte.
void calibrerPorteDemarrage(bool horlogeFigee) {
  Serial.println(F("=== CALIBRATION PORTE AU DÉMARRAGE ==="));
  porteOuverte = true;  // on ne sait pas encore où elle est
  erreurSeLeveSeule = false;
  etatActuel = ARRET;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("Calibration..."));
  
  // 1. Vérifier état initial capteurs
  bool hautActif = (digitalRead(FIN_COURSE_HAUT) == LOW);
  bool basActif = (digitalRead(FIN_COURSE_BAS) == LOW);
  
  Serial.print(F("État initial: HAUT="));
  Serial.print(hautActif ? F("ON") : F("OFF"));
  Serial.print(F(" BAS="));
  Serial.println(basActif ? F("ON") : F("OFF"));
  
  if (hautActif && basActif) {
    Serial.println(F("ERREUR: Les deux capteurs sont activés!"));
    erreurActuelle = ERREUR_CAPTEURS_INCOHERENTS;
    erreurSeLeveSeule = true;
    return;
  }
  
  // 2. Aller en position BAS
  // Avec de la corde à reprendre, la remontée vérifie la basse elle-même
  if (basActif && cordeARattraper == 0) {
    if (!verifierBasse()) {
      return;
    }
    delay(500);
  }
  Serial.println(F("Descente vers position BAS..."));
  lancerFermeture();
  attendreFinMouvement();
  if (erreurEnCours()) {
    return;
  }
  if (etatActuel == ERREUR_OBSTACLE) {
    Serial.println(F("ERREUR: Timeout fermeture lors calibration!"));
    etatActuel = ARRET;
    erreurActuelle = ERREUR_CAPTEUR_FIN_COURSE_HS;
    return;
  }
  Serial.println(F("Position BAS atteinte"));
  delay(500);
  
  // La porte reste fermée pendant les heures de nuit, ou si l'heure n'est pas
  // fiable. L'ouverture du matin se fait alors par la logique automatique.
  DateTime maintenant = heureLocale();
  if (!heureFiable(maintenant, horlogeFigee) ||
      heuresDeNuit(maintenant.hour(), maintenant.minute())) {
    Serial.println(F("Nuit ou heure non fiable: porte laissée fermée"));
    lcd.setCursor(0, 1);
    lcd.print(F("Reste fermee    "));
    delay(1000);
    return;
  }
  
  // 3. Monter en position HAUT
  Serial.println(F("Montée vers position HAUT..."));
  lancerOuverture();
  attendreFinMouvement();
  if (etatActuel == ERREUR_OBSTACLE) {
    Serial.println(F("ERREUR: Timeout ouverture lors calibration!"));
    etatActuel = ARRET;
    erreurActuelle = ERREUR_CAPTEUR_FIN_COURSE_HS;
    return;
  }
  Serial.println(F("Position HAUT atteinte"));
  
  Serial.println(F("=== CALIBRATION RÉUSSIE ==="));
  lcd.setCursor(0, 1);
  lcd.print(F("Calibr. OK      "));
  delay(1000);
}

// Bus coincé et moteur en marche : les 32 caractères de l'écran retarderaient
// son arrêt de plus d'une demi-seconde.
bool ecranSuspendu() {
  return dernierEchangeDepasse && porteEnMouvement();
}

// ============================================================================
// SETUP
// ============================================================================
void setup() {
  Serial.begin(9600);
  Serial.println(F("\n\n=========================================="));
  Serial.println(F("POULAILLER AUTOMATIQUE v1.6.0"));
  Serial.println(F("==========================================\n"));
  
  // Configuration pins
  pinMode(MOTEUR_PIN1, OUTPUT);
  pinMode(MOTEUR_PIN2, OUTPUT);
  pinMode(FIN_COURSE_HAUT, INPUT_PULLUP);
  pinMode(FIN_COURSE_BAS, INPUT_PULLUP);
  pinMode(LED_COUPURE, OUTPUT);
  
  arreterMoteur();
  
  // Avant tout échange : un bus coincé ne doit pas arrêter le programme, ni
  // empêcher la porte de se fermer
  Wire.setWireTimeout(DELAI_BUS_US, true);
  
  // Initialisation LCD
  lcd.init();
  lcd.backlight();
  lcdAllume = true;
  lcd.setCursor(0, 0);
  lcd.print(F("Poulailler v1.6"));
  lcd.setCursor(0, 1);
  lcd.print(F("Encodeur KY-040"));
  delay(2000);
  
  // Initialisation encodeur rotatif
  initRotaryEncoder();
  
  lcd.setCursor(0, 1);
  lcd.print(F("Init RTC...     "));
  
  // Initialisation RTC
  // Sans horloge, le programme continue : la lumière peut encore fermer
  if (!rtc.begin()) {
    horlogeAbsente = true;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("ERREUR RTC!"));
    Serial.println(F("RTC non trouvé !"));
    delay(2000);
  }
  
  // Charger paramètres EEPROM
  chargerParametresEEPROM();
  
  // Vérifier perte alimentation RTC
  if (rtc.lostPower()) {
    coupureCourant = true;
    Serial.println(F("ATTENTION: RTC a perdu l'alimentation"));
  }
  
  // CALIBRATION PORTE AU DÉMARRAGE
  calibrerPorteDemarrage(false);
  
  // Si erreur critique lors calibration, bloquer
  if (erreurActuelle >= 1 && erreurActuelle <= 9) {
    Serial.println(F("ERREUR CRITIQUE lors calibration - Arrêt automatique"));
    modeAutomatiqueActif = false;
  }
  
  Serial.println(F("\n=== SYSTÈME INITIALISÉ ==="));
  Serial.println(F("Paramètres:"));
  Serial.print(F("  Heure ouverture: "));
  Serial.print(heureOuverture);
  Serial.print(F(":"));
  Serial.println(minuteOuverture);
  Serial.print(F("  Heure min fermeture: "));
  Serial.print(heureMinFermeture);
  Serial.print(F(":"));
  Serial.println(minuteMinFermeture);
  Serial.print(F("  Seuil luminosité: "));
  Serial.println(seuilLumiere);
  Serial.print(F("  Temporisation: "));
  Serial.print(tempoFermetureMinutes);
  Serial.println(F(" min"));
  
  lcd.clear();
  derniereActivite = millis();
}

// ============================================================================
// LOOP
// ============================================================================
void loop() {
  DateTime maintenant = heureLocale();
  
  // Mise à jour encodeur rotatif
  updateRotaryEncoder();
  
  // Gestion des erreurs
  gererErreurs();
  
  // Si erreur critique, bloquer automatique
  if (erreurActuelle >= 1 && erreurActuelle <= 9) {
    modeAutomatiqueActif = false;
  }
  
  // Timeout mode réglage → retour mode normal + extinction LCD
  if (modeActuel != MODE_NORMAL && millis() - debutModeReglage > TIMEOUT_REGLAGE) {
    Serial.println(F("Timeout réglage → MODE_NORMAL"));
    modeActuel = MODE_NORMAL;
    lcd.clear();
    if (!erreurEnCours()) {
      eteindreLCD();
    }
  }
  
  // Clignotement en mode réglage
  if (millis() - dernierClignotement > 500) {
    dernierClignotement = millis();
    clignotement = !clignotement;
  }
  
  // Réveil automatique LCD pendant temporisation fermeture
  if (lumiereFaibleDetectee && !lcdAllume) {
    if (millis() - dernierAllumageMinute >= INTERVAL_AFFICHAGE_MINUTE) {
      allumerLCD();
      dernierAllumageMinute = millis();
    }
  }
  
  // Extinction automatique LCD (seulement en mode normal ; une alerte ne
  // l'empêche pas, une erreur si)
  if (lcdAllume && 
      modeActuel == MODE_NORMAL && 
      etatActuel == ARRET && 
      !lumiereFaibleDetectee && 
      !erreurEnCours() &&
      (millis() - derniereActivite > TIMEOUT_LCD)) {
    Serial.println(F("Extinction auto LCD"));
    eteindreLCD();
  }
  
  // Rafraîchissement LCD (throttlé à 200ms)
  if (lcdAllume && !ecranSuspendu() &&
      (millis() - dernierRafraichissementLCD >= INTERVALLE_RAFRAICHISSEMENT_LCD)) {
    dernierRafraichissementLCD = millis();
    
    // Une erreur prend tout l'écran ; une alerte seulement la ligne 1. Pendant
    // une erreur d'horloge, les réglages de date restent visibles
    if (erreurEnCours() && !(erreurHorloge() && reglageDateEnCours())) {
      afficherMessageErreur();
    } else {
      gererAffichageLCD(maintenant);
    }
  }
  
  // L'ouverture devient due à l'heure dite, quel que soit le mode
  suivreOuvertureDue(maintenant);
  
  // Logique automatique (seulement si mode actif et pas d'erreur ; une alerte
  // ne la suspend pas)
  if (modeActuel == MODE_NORMAL && modeAutomatiqueActif && !erreurEnCours()) {
    if (millis() - dernierTimeCheck > 1000) {
      dernierTimeCheck = millis();
      
      int valeurLumiere = analogRead(CAPTEUR_LUMIERE);
      
      // Ouverture du matin : tentée une seule fois, dès qu'aucun mouvement
      // n'est en cours, y compris après un obstacle
      if (ouvertureDue && !porteEnMouvement()) {
        ouvertureDue = false;
        if (!porteOuverte || etatActuel == ERREUR_OBSTACLE) {
          Serial.print(F("Heure ouverture ("));
          Serial.print(heureOuverture);
          Serial.print(F(":"));
          Serial.print(minuteOuverture);
          Serial.println(F(") - Ouverture automatique"));
          ouvrirPorte();
        }
      }
      
      if (heuresDeNuit(maintenant.hour(), maintenant.minute())) {
        // La nuit, une porte crue ouverte se ferme quelle que soit la lumière,
        // 10 min après le dernier mouvement
        lumiereFaibleDetectee = false;
        debutLumiereFaible = 0;
        if (porteOuverte && !porteEnMouvement() &&
            millis() - finDernierMouvement >= DELAI_REESSAI_NUIT) {
          Serial.println(F("Heures de nuit - Fermeture"));
          fermerPorte();
        }
      } else if (erreurActuelle != ALERTE_CAPTEUR_LUMIERE) {
        // Fermeture avec temporisation, sauf si le capteur de lumière est en
        // alerte : seule reste alors la fermeture des heures de nuit
        gererFermetureLumiere(valeurLumiere, maintenant.hour(), maintenant.minute());
      }
    }
  }
  
  // Horloge en panne : le reste de l'automatique est suspendu, pas la fermeture
  // à la nuit
  gererNuitSansHorloge();
  
  // Surveillance du moteur : à chaque passage, même pendant les réglages, une
  // erreur ou une alerte. Un mouvement commencé se termine toujours.
  gererMouvementPorte();
  
  delay(10); // Loop rapide pour encodeur
}

// Suite du code dans le prochain message...

// ============================================================================
// FONCTIONS GESTION ERREURS / ERROR MANAGEMENT FUNCTIONS
// ============================================================================
// Un seul code est gardé, avec cette priorité : erreur, puis alerte de lumière,
// puis alerte de tension, puis alerte de courant. Un code n'en remplace jamais un plus prioritaire.
bool erreurEnCours() {
  return erreurActuelle >= 1 && erreurActuelle <= 9;
}

// Après l'acquittement d'une erreur : savoir de nouveau où est la porte.
// L'erreur est déjà effacée et l'automatique réactivée, pour que la calibration
// puisse lever une nouvelle erreur.
void reprendreApresErreur(uint8_t erreurEffacee) {
  // Sortie des réglages, sans les enregistrer
  if (modeActuel != MODE_NORMAL) {
    modeActuel = MODE_NORMAL;
    lcd.clear();
  }
  
  // Un mouvement en cours se termine sous la surveillance normale
  if (porteEnMouvement()) {
    return;
  }
  
  bool hautActif = (digitalRead(FIN_COURSE_HAUT) == LOW);
  bool basActif = (digitalRead(FIN_COURSE_BAS) == LOW);
  bool horlogeFigee = (erreurEffacee == ERREUR_RTC_FIGE);
  
  DateTime maintenant = heureLocale();
  bool nuit = heureFiable(maintenant, horlogeFigee) &&
              heuresDeNuit(maintenant.hour(), maintenant.minute());
  
  // La haute seule active dit que la porte est ouverte, sauf pendant les heures
  // de nuit, où il faut la fermer. La basse seule ne suffit pas à la croire
  // fermée : elle peut être collée, la calibration le vérifie.
  if (hautActif && !basActif && !nuit) {
    porteOuverte = true;
    etatActuel = ARRET;
    return;
  }
  
  // Tous les autres cas
  calibrerPorteDemarrage(horlogeFigee);
  lcd.clear();
  derniereActivite = millis();
}

bool finDeCourseBasseActive() {
  return digitalRead(FIN_COURSE_BAS) == LOW;
}

bool erreurFinDeCourse() {
  return erreurActuelle == ERREUR_CAPTEURS_INCOHERENTS ||
         erreurActuelle == ERREUR_CAPTEUR_FIN_COURSE_HS;
}

// Passe avant toute autre erreur ou alerte.
void leverErreurFinDeCourse() {
  bool lesDeux = digitalRead(FIN_COURSE_HAUT) == LOW &&
                 digitalRead(FIN_COURSE_BAS) == LOW;
  erreurActuelle = lesDeux ? ERREUR_CAPTEURS_INCOHERENTS
                           : ERREUR_CAPTEUR_FIN_COURSE_HS;
  erreurSeLeveSeule = false;
  modeAutomatiqueActif = false;
  allumerLCD();
}

// À l'arrêt, une fin de course qui contredit la position connue pendant 30 s est
// une erreur. Elle se lève seule quand la contradiction a cessé aussi longtemps.
void surveillerPosition() {
  static unsigned long depuis = 0;  // dernier passage sans rien à constater
  bool hautActif = (digitalRead(FIN_COURSE_HAUT) == LOW);
  bool basActif = (digitalRead(FIN_COURSE_BAS) == LOW);
  bool contredite = porteOuverte ? basActif : hautActif;
  
  if (erreurFinDeCourse()) {
    if (!erreurSeLeveSeule || porteEnMouvement() || contredite || (hautActif && basActif)) {
      depuis = millis();
    } else if (millis() - depuis >= DELAI_CONTRADICTION) {
      Serial.println(F("Fins de course de nouveau cohérents"));
      erreurActuelle = AUCUNE_ERREUR;
      modeAutomatiqueActif = true;
      lcd.clear();
      derniereActivite = millis();
    }
  } else if (etatActuel != ARRET || cordeARattraper > 0 || !contredite) {
    depuis = millis();
  } else if (millis() - depuis >= DELAI_CONTRADICTION) {
    Serial.println(F("ERREUR: fin de course contre la position de la porte"));
    leverErreurFinDeCourse();
    erreurSeLeveSeule = true;
  }
}

void suivreOuvertureDue(DateTime maintenant) {
  // Une horloge absente ou aberrante n'atteint aucune heure
  bool aLHeure = !horlogeAbsente && anneeRTCValide(maintenant.year()) &&
                 maintenant.hour() == heureOuverture &&
                 maintenant.minute() == minuteOuverture;
  if (aLHeure && !heureOuvertureVue) {
    ouvertureDue = true;
    debutOuvertureDue = millis();
  }
  heureOuvertureVue = aLHeure;
  if (ouvertureDue && millis() - debutOuvertureDue >= DUREE_OUVERTURE_DUE) {
    ouvertureDue = false;
  }
}

void gererErreurs() {
  // Note: Vérification capteurs fin de course déplacée AVANT mouvement porte
  // (voir verifierCoherenceCapteurs() appelée dans ouvrirPorte/fermerPorte)
  verifierCapteurLuminosite();
  verifierRTC();
  verifierTension();
  surveillerPosition();
  gererLEDErreur();
}

bool verifierCoherenceCapteurs() {
  // Vérification capteurs AVANT mouvement porte
  // Retourne true si OK, false si erreur
  
  if (digitalRead(FIN_COURSE_HAUT) == LOW && 
      digitalRead(FIN_COURSE_BAS) == LOW) {
    
    Serial.println(F("Incohérence capteurs détectée, vérification dans 3s..."));
    allumerLCD();  // Allumer LCD pour signaler
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(F("Test capteurs"));
    lcd.setCursor(0, 1);
    lcd.print(F("Attente 3s..."));
    
    delay(3000);  // Attendre 3 secondes (poule part)
    
    // Revérifier
    if (digitalRead(FIN_COURSE_HAUT) == LOW && 
        digitalRead(FIN_COURSE_BAS) == LOW) {
      
      // Toujours incohérent après 3s → ERREUR confirmée
      Serial.println(F("ERREUR: Capteurs incohérents confirmé (3s)"));
      if (!erreurFinDeCourse()) {
        leverErreurFinDeCourse();
        erreurSeLeveSeule = true;
      }
      lcd.clear();
      return false;
      
    } else {
      Serial.println(F("Incohérence capteurs résolue (contact fugitif)"));
      lcd.clear();
      return true;
    }
  }
  
  return true;  // Capteurs OK
}

void verifierCapteurLuminosite() {
  static bool test_en_cours = false;
  static bool premiere_lecture_nulle = false;
  
  DateTime maintenant = heureLocale();
  int heure = maintenant.hour();
  int minute = maintenant.minute();
  int seconde = maintenant.second();
  
  // Test quotidien à 13h avec confirmation 1 minute après
  // On teste UNIQUEMENT lumiere=0 (nuit à 13h = capteur HS critique)
  // lumiere=1023 (soleil) n'est pas dangereux, pas de test
  
  if (heure == 13 && minute == 0 && seconde == 0) {
    // Premier test à 13:00:00
    int lumiere = analogRead(CAPTEUR_LUMIERE);
    
    if (lumiere == 0) {
      Serial.print(F("Test capteur 13h00: lumiere=0 (suspect), confirmation dans 1 min"));
      premiere_lecture_nulle = true;
      test_en_cours = true;
    } else {
      Serial.print(F("Test capteur 13h00: OK (valeur="));
      Serial.print(lumiere);
      Serial.println(F(")"));
      
      // Capteur OK → reset alerte si elle existait
      if (erreurActuelle == ALERTE_CAPTEUR_LUMIERE) {
        Serial.println(F("Capteur luminosité réparé"));
        erreurActuelle = AUCUNE_ERREUR;
      }
      
      premiere_lecture_nulle = false;
      test_en_cours = false;
    }
  }
  
  // Confirmation à 13:01:00 si première lecture était nulle
  if (heure == 13 && minute == 1 && seconde == 0 && test_en_cours && premiere_lecture_nulle) {
    int lumiere = analogRead(CAPTEUR_LUMIERE);
    
    if (lumiere == 0) {
      // Confirmé : capteur indique nuit à 13h → HS !
      if (erreurActuelle != ALERTE_CAPTEUR_LUMIERE && !erreurEnCours()) {
        Serial.println(F("ALERTE: Capteur luminosité HS confirmé (nuit à 13h)"));
        erreurActuelle = ALERTE_CAPTEUR_LUMIERE;
      }
    } else {
      // Fausse alerte, c'était juste un glitch
      Serial.print(F("Test capteur 13h01: OK finalement (valeur="));
      Serial.print(lumiere);
      Serial.println(F(")"));
    }
    
    test_en_cours = false;
    premiere_lecture_nulle = false;
  }
  
  // Reset flags si on a raté la fenêtre de test
  if (heure == 13 && minute >= 2) {
    test_en_cours = false;
    premiere_lecture_nulle = false;
  }
}

void verifierRTC() {
  DateTime maintenant = lireHorloge();
  
  // Une erreur de fins de course passe avant : la position n'est pas connue
  if (erreurFinDeCourse()) {
    return;
  }
  
  // Année aberrante, ou horloge absente, quelle que soit l'année lue
  if (horlogeAbsente || !anneeRTCValide(maintenant.year())) {
    if (erreurActuelle != ERREUR_RTC_ABERRANT) {
      Serial.print(F("ERREUR: RTC année aberrante ("));
      Serial.print(maintenant.year());
      Serial.println(F(")"));
      erreurActuelle = ERREUR_RTC_ABERRANT;
    }
    return;
  }
  
  // Heure figée (vérifier toutes les 2 minutes)
  if (millis() - derniere_verification_rtc > 120000) {
    // Première vérification : juste enregistrer le DateTime complet
    if (!rtc_verification_initialisee) {
      derniere_datetime_rtc = maintenant;
      rtc_verification_initialisee = true;
      Serial.println(F("Vérification RTC initialisée"));
    } else {
      // Vérifications suivantes : comparer les timestamps complets
      // Si exactement le même timestamp après 2 minutes → RTC figé !
      if (derniere_datetime_rtc.unixtime() == maintenant.unixtime()) {
        if (erreurActuelle != ERREUR_RTC_FIGE) {
          Serial.println(F("ERREUR: RTC figé (timestamp identique après 2 min)"));
          erreurActuelle = ERREUR_RTC_FIGE;
        }
      }
      // Enregistrer le nouveau timestamp pour prochaine comparaison
      derniere_datetime_rtc = maintenant;
    }
    derniere_verification_rtc = millis();
  }
}

void verifierTension() {
  static unsigned long derniere_verification_tension = 0;
  
  if (millis() - derniere_verification_tension > 60000) {
    long vcc = readVcc();
    if (vcc < 4500) {
      if (erreurActuelle == AUCUNE_ERREUR ||
          erreurActuelle == ALERTE_CAPTEUR_COURANT) {
        Serial.print(F("ALERTE: Tension faible ("));
        Serial.print(vcc);
        Serial.println(F("mV)"));
        erreurActuelle = ALERTE_TENSION_FAIBLE;
      }
    }
    derniere_verification_tension = millis();
  }
}

void gererLEDErreur() {
  if (erreurActuelle >= 1 && erreurActuelle <= 9) {
    // Erreur critique → LED rapide 200ms
    if (millis() - dernierTempsLED > 200) {
      dernierTempsLED = millis();
      etatLED = !etatLED;
      digitalWrite(LED_COUPURE, etatLED);
    }
  } else if (erreurActuelle >= 10 && erreurActuelle <= 19) {
    // Alerte → LED lente 1000ms
    if (millis() - dernierTempsLED > 1000) {
      dernierTempsLED = millis();
      etatLED = !etatLED;
      digitalWrite(LED_COUPURE, etatLED);
    }
  } else if (coupureCourant) {
    // Coupure RTC → LED 500ms
    if (millis() - dernierTempsLED > 500) {
      dernierTempsLED = millis();
      etatLED = !etatLED;
      digitalWrite(LED_COUPURE, etatLED);
    }
  } else {
    digitalWrite(LED_COUPURE, LOW);
  }
}

void afficherMessageErreur() {
  lcd.clear();
  lcd.setCursor(0, 0);
  
  switch (erreurActuelle) {
    case ERREUR_CAPTEURS_INCOHERENTS:
      lcd.print(F("ERR: CAPTEURS"));
      lcd.setCursor(0, 1);
      lcd.print(F("2 actifs! 5s=OK"));
      break;
      
    case ERREUR_CAPTEUR_FIN_COURSE_HS:
      lcd.print(F("ERR: CAPTEUR"));
      lcd.setCursor(0, 1);
      lcd.print(F("Fin course HS"));
      break;
      
    case ERREUR_RTC_ABERRANT:
      lcd.print(F("ERR: HORLOGE"));
      lcd.setCursor(0, 1);
      lcd.print(F("Heure aberrante"));
      break;
      
    case ERREUR_RTC_FIGE:
      lcd.print(F("ERR: HORLOGE"));
      lcd.setCursor(0, 1);
      lcd.print(F("RTC fige"));
      break;
      
    // Pas d'écran à part : une alerte s'affiche dans l'affichage normal
    case AUCUNE_ERREUR:
    case ALERTE_CAPTEUR_LUMIERE:
    case ALERTE_TENSION_FAIBLE:
    case ALERTE_CAPTEUR_COURANT:
      break;
  }
}

// ============================================================================
// FONCTIONS LCD
// ============================================================================
void allumerLCD() {
  if (!lcdAllume) {
    lcd.backlight();
    lcdAllume = true;
    Serial.println(F("LCD allumé"));
  }
  derniereActivite = millis();
}

void eteindreLCD() {
  if (lcdAllume) {
    lcd.noBacklight();
    lcdAllume = false;
    Serial.println(F("LCD éteint"));
  }
}

// Ligne 2, moteur en marche ou pendant la relecture de la basse
void afficherMouvement() {
  lcd.setCursor(0, 1);
  if (etatActuel == OUVERTURE) {
    lcd.print(F("Ouverture...    "));
  } else if (etatActuel == FERMETURE) {
    lcd.print(F("Fermeture...    "));
  } else {
    lcd.print(F("Remontee...     "));
  }
}

// « Mot: 320mA 12.1V » : le courant le plus fort et la tension la plus basse de
// la dernière marche. « >819 » quand le moteur a forcé.
void afficherReleve() {
  if (!releveValide || !capteurPresent) {
    lcd.print(F("Mot: ?          "));
    return;
  }
  lcd.print(F("Mot:"));
  if (releveCourant >= COURANT_FORCE_MA) {
    lcd.print(">");
    lcd.print(COURANT_MAX_MA);
  } else {
    lcd.print(" ");
    if (releveCourant < 10) lcd.print("  ");
    else if (releveCourant < 100) lcd.print(" ");
    lcd.print(releveCourant);
  }
  lcd.print(F("mA "));
  int dixiemes = (releveTension + 50) / 100;
  if (dixiemes < 100) lcd.print(" ");
  lcd.print(dixiemes / 10);
  lcd.print(".");
  lcd.print(dixiemes % 10);
  lcd.print("V");
}

void gererAffichageLCD(DateTime maintenant) {
  lcd.setCursor(0, 0);
  
  switch (modeActuel) {
    case MODE_NORMAL:
      // Chaque ligne s'écrit sur 16 caractères : rien ne reste du texte
      // précédent, sans effacer l'écran.
      // Ligne 1: l'alerte, sinon l'heure, la luminosité et le relevé du moteur
      // tour à tour, 3s chacun
      if (erreurActuelle == ALERTE_CAPTEUR_LUMIERE) {
        lcd.print(F("ALERTE LUMIERE  "));
      } else if (erreurActuelle == ALERTE_TENSION_FAIBLE) {
        lcd.print(F("ALERTE TENSION  "));
      } else if (erreurActuelle == ALERTE_CAPTEUR_COURANT) {
        lcd.print(F("ALERTE COURANT  "));
      } else {
        if (millis() - dernierAlternanceLCD > 3000) {
          dernierAlternanceLCD = millis();
          pageLigne1 = (pageLigne1 + 1) % 3;
        }
        
        if (pageLigne1 == 2) {
          afficherReleve();
        } else if (pageLigne1 == 1) {
          int lumiere = analogRead(CAPTEUR_LUMIERE);
          lcd.print(F("Lum:"));
          if (lumiere < 10) lcd.print("   ");
          else if (lumiere < 100) lcd.print("  ");
          else if (lumiere < 1000) lcd.print(" ");
          lcd.print(lumiere);
          lcd.print(F("        "));
        } else {
          if (maintenant.hour() < 10) lcd.print("0");
          lcd.print(maintenant.hour());
          lcd.print(":");
          if (maintenant.minute() < 10) lcd.print("0");
          lcd.print(maintenant.minute());
          lcd.print(F("           "));
        }
      }
      
      // Ligne 2: Statut porte. L'obstacle passe avant la temporisation, qui
      // repart dès la fermeture lancée et le cacherait.
      lcd.setCursor(0, 1);
      if (porteEnMouvement()) {
        afficherMouvement();
      } else if (etatActuel == ERREUR_OBSTACLE) {
        lcd.print(arretParForce ? F("ERR MOTEUR FORCE") : F("ERR OBSTACLE    "));
      } else if (lumiereFaibleDetectee) {
        unsigned long duree = tempoFermetureMinutes * 60000UL;
        unsigned long ecoule = millis() - debutLumiereFaible;
        // La temporisation peut être écoulée avant que la logique l'ait vu
        unsigned long tempsRestant = ecoule < duree ? (duree - ecoule) / 60000UL + 1 : 1;
        lcd.print(F("Ferme dans "));
        lcd.print(tempsRestant);
        lcd.print(tempsRestant < 10 ? F("mn  ") : F("mn "));
      } else {
        lcd.print(porteOuverte ? F("Porte ouverte   ") : F("Porte fermee    "));
      }
      break;
      
    case MODE_REGLAGE_HEURE_OUVERTURE:
      lcd.print(F("Ouv:"));
      if (clignotement) {
        lcd.print(F("  :"));  // 2 espaces pour l'heure
      } else {
        if (heureOuverture < 10) lcd.print("0");
        lcd.print(heureOuverture);
        lcd.print(":");
      }
      if (minuteOuverture < 10) lcd.print("0");
      lcd.print(minuteOuverture);
      lcd.print(F("      "));
      lcd.setCursor(0, 1);
      lcd.print(F("Tourner encodeur"));
      break;
      
    case MODE_REGLAGE_MINUTE_OUVERTURE:
      lcd.print(F("Ouv:"));
      if (heureOuverture < 10) lcd.print("0");
      lcd.print(heureOuverture);
      lcd.print(":");
      if (clignotement) {
        lcd.print(F("  "));
      } else {
        if (minuteOuverture < 10) lcd.print("0");
        lcd.print(minuteOuverture);
      }
      lcd.print(F("      "));
      lcd.setCursor(0, 1);
      lcd.print(F("Tourner encodeur"));
      break;
      
    case MODE_REGLAGE_HEURE_MIN_FERMETURE:
      lcd.print(F("MinF:"));
      if (clignotement) {
        lcd.print(F("  :"));  // 2 espaces pour l'heure
      } else {
        if (heureMinFermeture < 10) lcd.print("0");
        lcd.print(heureMinFermeture);
        lcd.print(":");
      }
      if (minuteMinFermeture < 10) lcd.print("0");
      lcd.print(minuteMinFermeture);
      lcd.print(F("     "));
      lcd.setCursor(0, 1);
      lcd.print(F("Heure min ferm. "));
      break;
      
    case MODE_REGLAGE_MINUTE_MIN_FERMETURE:
      lcd.print(F("MinF:"));
      if (heureMinFermeture < 10) lcd.print("0");
      lcd.print(heureMinFermeture);
      lcd.print(":");
      if (clignotement) {
        lcd.print(F("  "));
      } else {
        if (minuteMinFermeture < 10) lcd.print("0");
        lcd.print(minuteMinFermeture);
      }
      lcd.print(F("     "));
      lcd.setCursor(0, 1);
      lcd.print(F("Tourner encodeur"));
      break;
      
    case MODE_REGLAGE_HEURE_MAX_FERMETURE:
      lcd.print(F("MaxF:"));
      if (clignotement) {
        lcd.print(F("  :"));  // 2 espaces pour l'heure
      } else {
        if (heureMaxFermeture < 10) lcd.print("0");
        lcd.print(heureMaxFermeture);
        lcd.print(":");
      }
      if (minuteMaxFermeture < 10) lcd.print("0");
      lcd.print(minuteMaxFermeture);
      lcd.print(F("     "));
      lcd.setCursor(0, 1);
      lcd.print(F("Heure max ferm. "));
      break;
      
    case MODE_REGLAGE_MINUTE_MAX_FERMETURE:
      lcd.print(F("MaxF:"));
      if (heureMaxFermeture < 10) lcd.print("0");
      lcd.print(heureMaxFermeture);
      lcd.print(":");
      if (clignotement) {
        lcd.print(F("  "));
      } else {
        if (minuteMaxFermeture < 10) lcd.print("0");
        lcd.print(minuteMaxFermeture);
      }
      lcd.print(F("     "));
      lcd.setCursor(0, 1);
      lcd.print(F("Tourner encodeur"));
      break;
      
    case MODE_REGLAGE_SEUIL:
      {
        lcd.print(F("Seuil: "));
        lcd.print(seuilLumiere);
        lcd.print(F("     "));
        lcd.setCursor(0, 1);
        int valeurActuelle = analogRead(CAPTEUR_LUMIERE);
        lcd.print(F("Actuel: "));
        lcd.print(valeurActuelle);
        lcd.print(F("     "));
      }
      break;
      
    case MODE_REGLAGE_TEMPO_FERMETURE:
      lcd.print(F("Tempo: "));
      if (tempoFermetureMinutes < 10) lcd.print(" ");
      lcd.print(tempoFermetureMinutes);
      lcd.print(F("mn     "));
      lcd.setCursor(0, 1);
      lcd.print(F("Anti-nuages     "));
      break;
      
    case MODE_REGLAGE_TIMEOUT_OUVERTURE:
      lcd.print(F("T.ouv: "));
      if (timeoutOuverture < 10) lcd.print(" ");
      lcd.print(timeoutOuverture);
      lcd.print(F("s      "));
      lcd.setCursor(0, 1);
      lcd.print(F("Timeout moteur  "));
      break;
      
    case MODE_REGLAGE_TIMEOUT_FERMETURE:
      lcd.print(F("T.fer: "));
      if (timeoutFermeture < 10) lcd.print(" ");
      lcd.print(timeoutFermeture);
      lcd.print(F("s      "));
      lcd.setCursor(0, 1);
      lcd.print(F("Timeout moteur  "));
      break;
      
    case MODE_REGLAGE_JOUR:
    case MODE_REGLAGE_MOIS:
    case MODE_REGLAGE_ANNEE:
    case MODE_REGLAGE_HEURE:
    case MODE_REGLAGE_MINUTE:
      afficherReglageDate();
      break;
  }
}

// ============================================================================
// FONCTIONS EEPROM
// ============================================================================
void sauvegarderParametres() {
  EEPROM.write(HEURE_OUVERTURE_ADDR, heureOuverture);
  EEPROM.write(MINUTE_OUVERTURE_ADDR, minuteOuverture);
  EEPROM.write(HEURE_MIN_FERMETURE_ADDR, heureMinFermeture);
  EEPROM.write(MINUTE_MIN_FERMETURE_ADDR, minuteMinFermeture);
  EEPROM.write(HEURE_MAX_FERMETURE_ADDR, heureMaxFermeture);
  EEPROM.write(MINUTE_MAX_FERMETURE_ADDR, minuteMaxFermeture);
  EEPROM.write(SEUIL_EEPROM_ADDR, seuilLumiere & 0xFF);
  EEPROM.write(SEUIL_EEPROM_ADDR + 1, (seuilLumiere >> 8) & 0xFF);
  EEPROM.write(TEMPO_FERMETURE_ADDR, tempoFermetureMinutes);
  EEPROM.write(TIMEOUT_OUVERTURE_ADDR, timeoutOuverture);
  EEPROM.write(TIMEOUT_FERMETURE_ADDR, timeoutFermeture);
}

void chargerParametresEEPROM() {
  // Charger et valider chaque paramètre
  uint8_t h = EEPROM.read(HEURE_OUVERTURE_ADDR);
  if (h >= 6 && h <= 9) heureOuverture = h;
  
  uint8_t m = EEPROM.read(MINUTE_OUVERTURE_ADDR);
  if (m <= 59) minuteOuverture = m;
  
  h = EEPROM.read(HEURE_MIN_FERMETURE_ADDR);
  if (h >= 15 && h <= 17) heureMinFermeture = h;
  
  m = EEPROM.read(MINUTE_MIN_FERMETURE_ADDR);
  if (m <= 59) minuteMinFermeture = m;
  
  h = EEPROM.read(HEURE_MAX_FERMETURE_ADDR);
  if (h <= 23) heureMaxFermeture = h;
  
  m = EEPROM.read(MINUTE_MAX_FERMETURE_ADDR);
  if (m <= 59) minuteMaxFermeture = m;
  
  int seuil = EEPROM.read(SEUIL_EEPROM_ADDR) | (EEPROM.read(SEUIL_EEPROM_ADDR + 1) << 8);
  if (seuil >= 0 && seuil <= 1023) seuilLumiere = seuil;
  
  uint8_t tempo = EEPROM.read(TEMPO_FERMETURE_ADDR);
  if (tempo >= 10 && tempo <= 30) tempoFermetureMinutes = tempo;
  
  uint8_t tout = EEPROM.read(TIMEOUT_OUVERTURE_ADDR);
  if (tout >= 5 && tout <= 60) timeoutOuverture = tout;
  
  tout = EEPROM.read(TIMEOUT_FERMETURE_ADDR);
  if (tout >= 5 && tout <= 60) timeoutFermeture = tout;
}

// ============================================================================
// FONCTIONS MOTEUR
// ============================================================================
void lancerMoteur(bool monter) {
  preparerMesure();  // avant la mise en marche : un bus lent ne coûte rien
  digitalWrite(MOTEUR_PIN1, monter ? HIGH : LOW);
  digitalWrite(MOTEUR_PIN2, monter ? LOW : HIGH);
}

// Note l'état des fins de course au départ d'un mouvement
void noterDepart() {
  hautAuDepart = (digitalRead(FIN_COURSE_HAUT) == LOW);
  basAuDepart = (digitalRead(FIN_COURSE_BAS) == LOW);
  hautLibere = false;
  debutMouvementPorte = millis();
}

void lancerOuverture() {
  porteOuverte = true;  // dès maintenant, elle n'est plus certainement fermée
  dernierMouvementFermeture = false;
  etatActuel = OUVERTURE;
  noterDepart();
  lancerMoteur(true);
}

void lancerDescente() {
  etatActuel = FERMETURE;
  relectureBas = false;
  noterDepart();
  lancerMoteur(false);
}

// Une fermeture commence par une remontée s'il y a de la corde à reprendre, ou
// si la basse est active après un obstacle : elle est alors vérifiée.
void lancerFermeture() {
  dernierMouvementFermeture = true;
  bool basApresObstacle = etatActuel == ERREUR_OBSTACLE &&
                          digitalRead(FIN_COURSE_BAS) == LOW;
  if (cordeARattraper > 0 || basApresObstacle) {
    etatActuel = REMONTEE;
    noterDepart();
    lancerMoteur(true);
  } else {
    lancerDescente();
  }
}

void ouvrirPorte() {
  if (etatActuel == ARRET || etatActuel == ERREUR_OBSTACLE) {
    
    // VÉRIFICATION CAPTEURS AVANT mouvement
    if (!verifierCoherenceCapteurs()) {
      Serial.println(F(">>> ANNULATION ouverture (capteurs incohérents)"));
      return;  // Ne pas ouvrir
    }
    
    Serial.println(F(">>> OUVERTURE PORTE"));
    allumerLCD();
    lancerOuverture();
  }
}

void fermerPorte() {
  if (porteOuverte && (etatActuel == ARRET || etatActuel == ERREUR_OBSTACLE)) {
    
    // VÉRIFICATION CAPTEURS AVANT mouvement
    if (!verifierCoherenceCapteurs()) {
      Serial.println(F(">>> ANNULATION fermeture (capteurs incohérents)"));
      return;  // Ne pas fermer
    }
    
    // Basse déjà active sur une porte crue ouverte : ne pas bouger, la
    // surveillance de la position tranchera
    if (etatActuel == ARRET && cordeARattraper == 0 &&
        digitalRead(FIN_COURSE_BAS) == LOW) {
      return;
    }
    
    Serial.println(F(">>> FERMETURE PORTE"));
    allumerLCD();
    lancerFermeture();
  }
}

void arreterMoteur() {
  digitalWrite(MOTEUR_PIN1, LOW);
  digitalWrite(MOTEUR_PIN2, LOW);
  etatActuel = ARRET;
  finDernierMouvement = millis();
  publierReleve();
}

// La basse s'est activée : le moteur est arrêté, et elle est relue plus tard.
// Une poule a pu la toucher ; la descente reprend alors, avec ce qui reste du
// délai maximal.
void relireBas() {
  if (millis() - debutRelectureBas < DELAI_RELECTURE_BAS) {
    return;
  }
  relectureBas = false;
  if (digitalRead(FIN_COURSE_BAS) == LOW) {
    Serial.println(F("Porte fermée (capteur BAS)"));
    arreterMoteur();
    porteOuverte = false;
    arretsForce = 0;
  } else {
    debutMouvementPorte += millis() - debutRelectureBas;
    lancerMoteur(false);
  }
}

// Arrêt comme pour un obstacle
void arreterSurObstacle(bool force) {
  arreterMoteur();
  etatActuel = ERREUR_OBSTACLE;
  arretParForce = force;
  if (force) {
    arretsForce++;
  }
  allumerLCD();
}

// Fermeture qui n'aboutit pas : toute sa durée est de la corde déroulée en trop
void abandonnerFermeture(bool force) {
  unsigned long duree = millis() - debutMouvementPorte;
  unsigned long maximum = (unsigned long)timeoutFermeture * 1000;
  cordeARattraper = duree < maximum ? duree : maximum;
  arreterSurObstacle(force);
}

// Vrai si la haute s'active après s'être libérée plus d'une seconde : pendant une
// fermeture, la corde s'enroule à l'envers et la porte remonte.
bool porteRemonte() {
  if (digitalRead(FIN_COURSE_HAUT) == HIGH) {
    if (!hautLibere) {
      hautLibere = true;
      instantHautLibere = millis();
    }
    return false;
  }
  if (hautLibere && millis() - instantHautLibere > DELAI_HAUT_LIBERE) {
    return true;
  }
  hautLibere = false;
  return false;
}

// La remontée avant une fermeture : reprendre la corde
void gererRemontee() {
  bool hautActif = (digitalRead(FIN_COURSE_HAUT) == LOW);
  bool basActif = (digitalRead(FIN_COURSE_BAS) == LOW);
  if (!hautActif) {
    hautLibere = true;
  }
  
  unsigned long montee = millis() - debutMouvementPorte;
  // Une haute active depuis le départ ne compte pas : la corde est peut-être à
  // l'envers, et la porte doit d'abord redescendre
  bool hautCompte = !hautAuDepart || hautLibere;
  unsigned long limite = hautCompte
      ? cordeARattraper + (unsigned long)timeoutOuverture * 1000
      : cordeARattraper * 3 / 2;
  
  // Le moteur qui force compte comme la limite de temps
  if (!((hautActif && hautCompte) || (basAuDepart && !basActif) || montee > limite ||
        moteurForce())) {
    return;
  }
  
  arreterMoteur();
  cordeARattraper = 0;
  if (digitalRead(FIN_COURSE_BAS) == LOW) {
    redescendreEtSignaler(montee);
    return;
  }
  delay(500);
  lancerDescente();
}

void gererMouvementPorte() {
  // Moteur en marche : pas pendant la relecture de la basse
  if (porteEnMouvement() && !(etatActuel == FERMETURE && relectureBas)) {
    mesurerMoteur();
  }
  
  switch (etatActuel) {
    case OUVERTURE:
      if (millis() - debutMouvementPorte >
          (unsigned long)timeoutOuverture * 1000 + cordeARattraper) {
        Serial.println(F("Timeout ouverture - Obstacle"));
        arretsForce = 0;
        arreterSurObstacle(false);
      }
      else if (digitalRead(FIN_COURSE_HAUT) == LOW) {
        Serial.println(F("Porte ouverte (capteur HAUT)"));
        arreterMoteur();
        // Si la porte était déjà en haut, la corde n'a pas été reprise
        if (!hautAuDepart) {
          cordeARattraper = 0;
        }
        arretsForce = 0;
      }
      else if (moteurForce()) {
        Serial.println(F("Le moteur force à l'ouverture - Arrêt"));
        arreterSurObstacle(true);
      }
      break;
      
    case FERMETURE:
      if (relectureBas) {
        relireBas();
      }
      else if (millis() - debutMouvementPorte > (unsigned long)timeoutFermeture * 1000) {
        Serial.println(F("Timeout fermeture - Obstacle"));
        arretsForce = 0;
        abandonnerFermeture(false);
      }
      else if (porteRemonte()) {
        Serial.println(F("La porte remonte - Arrêt"));
        abandonnerFermeture(false);
      }
      else if (digitalRead(FIN_COURSE_BAS) == LOW) {
        digitalWrite(MOTEUR_PIN1, LOW);
        digitalWrite(MOTEUR_PIN2, LOW);
        relectureBas = true;
        debutRelectureBas = millis();
        publierReleve();
      }
      else if (moteurForce()) {
        Serial.println(F("Le moteur force à la fermeture - Arrêt"));
        abandonnerFermeture(true);
      }
      break;
      
    case REMONTEE:
      gererRemontee();
      break;
      
    case ARRET:
    case ERREUR_OBSTACLE:
      break;
  }
}

// ============================================================================
// GESTION LUMINOSITÉ
// ============================================================================
// Horloge en panne : une porte crue ouverte se ferme quand la lumière reste sous
// le seuil pendant toute la temporisation, sans regarder l'heure, même après un
// obstacle. Elle ne se rouvre pas seule.
void gererNuitSansHorloge() {
  bool concerne = modeActuel == MODE_NORMAL &&
                  (erreurActuelle == ERREUR_RTC_ABERRANT ||
                   erreurActuelle == ERREUR_RTC_FIGE) &&
                  porteOuverte &&
                  (etatActuel == ARRET || etatActuel == ERREUR_OBSTACLE);
  
  if (!concerne || analogRead(CAPTEUR_LUMIERE) >= seuilLumiere) {
    nuitSansHorloge = false;
  } else if (!nuitSansHorloge) {
    nuitSansHorloge = true;
    debutNuitSansHorloge = millis();
  } else if (millis() - debutNuitSansHorloge >= tempoFermetureMinutes * 60000UL) {
    Serial.println(F("Nuit sans horloge - Fermeture"));
    nuitSansHorloge = false;
    fermerPorte();
  }
}

void gererFermetureLumiere(int valeurLumiere, int heure, int minute) {
  if (!porteOuverte || heure <= heureOuverture) {
    lumiereFaibleDetectee = false;
    debutLumiereFaible = 0;
    return;
  }
  
  // Vérifier si on est après l'heure minimum de fermeture
  int minutesCourantes = heure * 60 + minute;
  int minutesMinFermeture = heureMinFermeture * 60 + minuteMinFermeture;
  
  if (minutesCourantes < minutesMinFermeture) {
    // Trop tôt pour fermer
    if (lumiereFaibleDetectee) {
      Serial.println(F("Lumière faible mais trop tôt pour fermer"));
      lumiereFaibleDetectee = false;
      debutLumiereFaible = 0;
    }
    return;
  }
  
  if (valeurLumiere < seuilLumiere) {
    if (!lumiereFaibleDetectee) {
      lumiereFaibleDetectee = true;
      debutLumiereFaible = millis();
      dernierAllumageMinute = millis();
      allumerLCD();
      Serial.print(F("Début temporisation fermeture ("));
      Serial.print(tempoFermetureMinutes);
      Serial.println(F(" min)"));
    } else if (millis() - debutLumiereFaible >= tempoFermetureMinutes * 60000UL) {
      Serial.println(F("Temporisation écoulée - Fermeture auto"));
      fermerPorte();
      lumiereFaibleDetectee = false;
    }
  } else {
    if (lumiereFaibleDetectee) {
      Serial.println(F("Lumière revenue - Annulation fermeture"));
      lumiereFaibleDetectee = false;
      debutLumiereFaible = 0;
    }
  }
}
