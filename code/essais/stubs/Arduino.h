// Remplacement d'Arduino.h : juste ce que le programme emploie.
#ifndef ARDUINO_H_SIMULE
#define ARDUINO_H_SIMULE

#include <cstdint>

#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2
const int A0 = 14;

#define F(texte) (texte)
#define constrain(x, bas, haut) ((x) < (bas) ? (bas) : ((x) > (haut) ? (haut) : (x)))

void pinMode(int broche, int mode);
void digitalWrite(int broche, int valeur);
int digitalRead(int broche);
int analogRead(int broche);
unsigned long millis();
void delay(unsigned long ms);

struct SerieSimulee {
  void begin(long) {}
  template <class T> void print(const T &) {}
  template <class T> void println(const T &) {}
};
inline SerieSimulee Serial;

// Registres du convertisseur, pour readVcc()
#define _BV(bit) (1 << (bit))
#define REFS0 6
#define MUX1 1
#define MUX2 2
#define MUX3 3
#define ADSC 6
#define bit_is_set(registre, bit) ((void)(registre), false)
inline uint8_t ADMUX = 0;
inline uint8_t ADCSRA = 0;
int lireADC(bool octetHaut);
#define ADCL lireADC(false)
#define ADCH lireADC(true)

#endif
