// Remplacement de RTClib : l'horloge suit le temps simulé (simulateur.cpp).
#pragma once
#include <cstdint>

class DateTime {
public:
  DateTime(uint32_t secondes = 0) : s(secondes) {}
  uint16_t year() const;
  uint8_t hour() const { return (s / 3600) % 24; }
  uint8_t minute() const { return (s / 60) % 60; }
  uint8_t second() const { return s % 60; }
  uint32_t unixtime() const { return s; }
private:
  uint32_t s;
};

class RTC_DS3231 {
public:
  bool begin() { return true; }
  bool lostPower();
  DateTime now();
};
