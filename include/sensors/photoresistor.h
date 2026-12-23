#pragma once
#include <Arduino.h>
#include <pin.h>

// Will depend on physical conditions
#define MIN_PHOT 5.f
#define MAX_PHOT 65.f

struct Photoresistor {
private:
  Pin m_pin;
  int m_min, m_max;

public:
  Photoresistor() = default;
  Photoresistor(uint8_t _pin, int _photoMin = MIN_PHOT, int _photoMax = MAX_PHOT) {
    attach(_pin, _photoMin, _photoMax);
  };

  void attach(uint8_t _pin, int _photoMin, int _photoMax) {
    m_pin = Pin(_pin, OUTPUT);    
    m_min = _photoMin;
    m_max = _photoMax;
  };

  int readRaw() { return analogRead(m_pin.m_number); }
  int readRange(int _rangeMin = 0, int _rangeMax = 100) {
    const float processedSlp = (m_max - m_min)/(_rangeMax - _rangeMin);
    return (readRaw() - m_min) * processedSlp + _rangeMin;
  }
  int readThreshold(uint32_t _threshold, uint32_t _hysteresis = 0) {
    uint32_t value = readRaw();
    if(value > _threshold) { return 1; } 
    if(value < _threshold - _hysteresis) { return -1; } 
    return 0;
  }
};