#pragma once
#include <Arduino.h>
#include <pin.h>

struct Pushbutton {
private:
  Pin m_pin;
  bool m_curr_press = false, m_prev_press = false;

  // Debouncing
  bool m_lastReading = true;
  uint32_t m_lastDebounceTime = 0;
  uint32_t m_debounceDelay = 50;

public:
  Pushbutton() = default;
  Pushbutton(uint8_t _pin, uint32_t _delay = 50) { attach(_pin, _delay); };

  void attach(uint8_t _pin, uint32_t _delay = 50) {
    m_pin = Pin(_pin, INPUT_PULLUP);
    m_debounceDelay = _delay;
    // Alternatively to INPUT_PULLUP, this is a way to take
    // it from a pull-down resistor to a pull-up resistor:
    // digitalWrite(_pin, HIGH);
  };

  void update() {
    m_prev_press = m_curr_press;
    m_curr_press = digitalRead(m_pin.m_number);  

    // Flickered
    if (m_curr_press != m_lastReading) {
      m_lastDebounceTime = millis();
    }

    m_lastReading = m_curr_press;

    // Stable threshold
    if ((millis() - m_lastDebounceTime) < m_debounceDelay) {
      m_curr_press = m_prev_press;
    }

  }

  bool getPrevious() { return m_prev_press; };
  bool getCurrent() { return m_curr_press; };

  bool pressed() { return !m_prev_press && m_curr_press; }
  bool released() { return m_prev_press && !m_curr_press; }
  bool held() { return m_prev_press && m_curr_press; }
};