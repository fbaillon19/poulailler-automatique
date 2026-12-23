// Remplacement de RTClib : l'horloge suit le temps simulé (simulateur.cpp).
#pragma once
#include <cstdint>

class DateTime {
public:
  DateTime(uint32_t secondes = 0) : s(secondes) {}
  DateTime(uint16_t annee, uint8_t mois, uint8_t jour, uint8_t heure = 0,
           uint8_t minute = 0, uint8_t seconde = 0);
  uint16_t year() const;
  uint8_t month() const;
  uint8_t day() const;
  uint8_t dayOfTheWeek() const { return (s / 86400 + 4) % 7; }  // 0 = dimanche
  uint8_t hour() const { return (s / 3600) % 24; }
  uint8_t minute() const { return (s / 60) % 60; }
  uint8_t second() const { return s % 60; }
  uint32_t unixtime() const { return s; }
private:
  uint32_t s;
};

class RTC_DS3231 {
public:
  bool begin();
  bool lostPower();
  DateTime now();
  void adjust(const DateTime &date);
};
