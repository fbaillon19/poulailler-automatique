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
  void backlight() {
    sim::echange();
    sim::ecranAllume = true;
  }
  void noBacklight() {
    sim::echange();
    sim::ecranAllume = false;
  }
  void setCursor(uint8_t c, uint8_t l) {
    octet();
    colonne = c;
    ligne = l;
  }
  void print(const char *texte) { ecrire(texte); }
  template <class T> void print(const T &nombre) { ecrire(std::to_string(nombre)); }

private:
  // Un octet envoyé à l'écran coûte six échanges
  void octet() {
    if (sim::moteurEnMarche()) ++sim::octetsEnMarche;
    for (int i = 0; i < 6; ++i) sim::echange();
  }
  void effacer() {
    octet();
    sim::ecran[0].assign(sim::COLONNES, ' ');
    sim::ecran[1].assign(sim::COLONNES, ' ');
    colonne = ligne = 0;
  }
  // Ce qui dépasse la dernière colonne est ignoré, mais signalé.
  void ecrire(const std::string &texte) {
    for (char c : texte) {
      octet();
      if (colonne < sim::COLONNES) sim::ecran[ligne][colonne] = c;
      else sim::debordement = true;
      ++colonne;
    }
  }
  int colonne = 0, ligne = 0;
};
