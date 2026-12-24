// Remplacement de Wire : le bus I2C simulé (simulateur.cpp), avec son délai de
// garde. Un bus coincé fait durer chaque échange, ceux de l'écran et de
// l'horloge compris.
#pragma once
#include <cstdint>

class TwoWire {
public:
  void begin() {}
  void setWireTimeout(uint32_t microsecondes, bool reinitialiser);
  bool getWireTimeoutFlag();
  void clearWireTimeoutFlag();
  void beginTransmission(uint8_t adresse);
  void write(uint8_t octet);
  uint8_t endTransmission();
  uint8_t requestFrom(uint8_t adresse, uint8_t nombre);
  int read();
};
extern TwoWire Wire;
