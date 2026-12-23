// Écran muet : aucun critère ne porte sur son contenu.
#pragma once
#include <cstdint>

class LiquidCrystal_I2C {
public:
  LiquidCrystal_I2C(uint8_t, uint8_t, uint8_t) {}
  void init() {}
  void clear() {}
  void backlight() {}
  void noBacklight() {}
  void setCursor(uint8_t, uint8_t) {}
  template <class T> void print(const T &) {}
};
