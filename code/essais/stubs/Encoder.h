// Encodeur qu'on ne tourne pas : aucun critère ne porte sur la rotation.
#pragma once
#include <cstdint>

class Encoder {
public:
  Encoder(uint8_t, uint8_t) {}
  int32_t read() { return 0; }
};
