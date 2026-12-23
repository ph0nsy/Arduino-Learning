#pragma once
#include <Arduino.h>
#include <pin.h>

#define LED_GROWTH_STEP 5

#define MORSE_DOT 100
#define MORSE_LINE 500
#define WORD_DELAY 400

struct LED {
  LED() = default;
  LED (uint8_t _pin, uint8_t _initialState = 0) { attach(_pin, _initialState); };

  void attach (uint8_t _pin, uint8_t _initialState = 0)
  { 
    m_pin = Pin(_pin, OUTPUT);
    m_state = _initialState;
  }

  Pin getPin() { return m_pin; }

  uint8_t getState_Analog() { return m_state; }
  bool getState_Digital() { return m_state > 0 ? true : false; }

  void grow() { m_state += LED_GROWTH_STEP; }
  void shrink() { m_state -= LED_GROWTH_STEP; }

  void setLED_Analog(uint8_t _state) { 
    setLED(_state); 
    analogWrite(m_pin.m_number, m_state);
  }
  void setLED_Digital(bool _state) { 
    setLED(_state); 
    digitalWrite(m_pin.m_number, m_state);
  }
  void toggleLED() { 
    m_state = m_state > 0 ? 0 : 1; 
    digitalWrite(m_pin.m_number, m_state);
  }
   
  void flash_LED(int _duration, int _downtime = 0) {
    toggleLED();
    delay(_duration);

    toggleLED();
    delay(_downtime > 0 ? _downtime : _duration);
  }

  void dot() { flash_LED(MORSE_DOT); }
  void line() { flash_LED(MORSE_LINE);}

private:
  Pin m_pin;
  uint8_t m_state = 0; // [0,1] or [0, 255] <=> [0V, 5V]

  void setLED(int _state) { 
    m_state = _state > 255 ? 255 : _state < 0 ? 0 : _state; 
  }

};