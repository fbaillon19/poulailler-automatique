// L'encodeur : sa position est celle que règle un essai.
#pragma once
#include <cstdint>
#include "simulateur.h"

class Encoder {
public:
  Encoder(uint8_t, uint8_t) {}
  int32_t read() { return sim::positionEncodeur; }
};
