#pragma once
#include <Arduino.h>
#include <pin.h>

struct TiltSw {
private:
  Pin m_pin;
  bool m_isUpright = true, m_prev = true;  

  // Debouncing
  bool m_lastReading = true;
  uint32_t m_lastDebounceTime = 0;
  uint32_t m_debounceDelay = 50;

public:
  TiltSw() = default;
  ~TiltSw() = default;
  TiltSw(uint8_t _pin, uint32_t _delay = 50) { attach(_pin, _delay); }

  void attach(uint8_t _pin, uint32_t _delay = 50) {
    m_pin = Pin(_pin, INPUT_PULLUP);
    m_debounceDelay = _delay;
  }

  void update() {
    m_prev = m_isUpright;
    m_isUpright = digitalRead(m_pin.m_number);
    
    // Flickered
    if (m_isUpright != m_lastReading) {
      m_lastDebounceTime = millis();
    }

    m_lastReading = m_isUpright;

    // Stable threshold
    if ((millis() - m_lastDebounceTime) < m_debounceDelay) {
      m_isUpright = m_prev;
    }
  }

  bool isUpright() { return m_isUpright; };
  bool changed() { return m_prev != m_isUpright; }
};