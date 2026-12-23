// EEPROM en mémoire, vierge (0xFF) au lancement du processus.
#pragma once
#include <cstdint>
#include <cstring>

struct EEPROMSimulee {
  uint8_t octets[1024];
  EEPROMSimulee() { std::memset(octets, 0xFF, sizeof octets); }
  uint8_t read(int adresse) { return octets[adresse]; }
  void write(int adresse, uint8_t valeur) { octets[adresse] = valeur; }
};
inline EEPROMSimulee EEPROM;
