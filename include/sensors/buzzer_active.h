#pragma once
#include <Arduino.h>
#include <pin.h>

#define MIN_BUZZ 60.f
#define MAX_BUZZ 10000.f

struct BuzzerActv {
private:
  Pin m_pin;
  int m_downtime = 0;

public:
  BuzzerActv() = default;
  BuzzerActv(uint8_t _pin, int _downtime = MAX_BUZZ) { attach(_pin, _downtime); };

  void attach(uint8_t _pin, int _downtime = MAX_BUZZ) {
    m_pin = Pin(_pin, OUTPUT);
    m_downtime = _downtime;
  };

  int getDowntime() { return m_downtime; };
  void setDowntime(int _downtime) { m_downtime = _downtime; };

  void buzzActive() {
    digitalWrite(m_pin.m_number, HIGH);
    delayMicroseconds(m_downtime);
    
    digitalWrite(m_pin.m_number, LOW);
    delayMicroseconds(m_downtime);
  };
};