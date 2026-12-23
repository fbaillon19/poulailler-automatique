// Écran de deux lignes de 16 caractères. Comme le vrai, print() écrase à partir
// du curseur sans effacer la suite : un reste de texte se voit.
#pragma once
#include <cstdint>
#include <string>

#include "simulateur.h"

class LiquidCrystal_I2C {
public:
  LiquidCrystal_I2C(uint8_t, uint8_t, uint8_t) {}
  void init() { effacer(); }
  void clear() {
    effacer();
    ++sim::effacements;
  }
  void backlight() { sim::ecranAllume = true; }
  void noBacklight() { sim::ecranAllume = false; }
  void setCursor(uint8_t c, uint8_t l) {
    colonne = c;
    ligne = l;
  }
  void print(const char *texte) { ecrire(texte); }
  template <class T> void print(const T &nombre) { ecrire(std::to_string(nombre)); }

private:
  void effacer() {
    sim::ecran[0].assign(sim::COLONNES, ' ');
    sim::ecran[1].assign(sim::COLONNES, ' ');
    colonne = ligne = 0;
  }
  // Ce qui dépasse la dernière colonne est ignoré, mais signalé.
  void ecrire(const std::string &texte) {
    for (char c : texte) {
      if (colonne < sim::COLONNES) sim::ecran[ligne][colonne] = c;
      else sim::debordement = true;
      ++colonne;
    }
  }
  int colonne = 0, ligne = 0;
};
