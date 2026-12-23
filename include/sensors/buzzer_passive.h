#pragma once
#include <Arduino.h>
#include <pin.h>

#define MIN_HZ 31U
#define A4_HZ 440U
#define NOTE2HZ(_nt, _octv) A4_HZ * pow(2, (float)(_nt/12)) * pow(2, (_octv-4))

enum ENote : int8_t { 
    C = -9, Csharp = -8, 
    D = -7, Dsharp = -6, 
    E = -5, 
    F = -4, Fsharp = -3, 
    G = -2, Gsharp = -1, 
    A = 0, Asharp = 1, 
    B = 2
};

struct BuzzerPssv {
private:
  Pin m_pin;
  uint16_t m_tone = MIN_HZ; 
  bool m_isPlaying = false;

public:
  BuzzerPssv() = default;
  BuzzerPssv(uint8_t _pin, uint16_t _hz = MIN_HZ) { attach(_pin, _hz); };

  void attach(uint8_t _pin, uint16_t _hz = MIN_HZ) {
    m_pin = Pin(_pin, OUTPUT);
    m_tone = _hz;
  };

  uint16_t getTone() { return m_tone; };
  void setTone(uint16_t _hz) { 
      m_tone = max(_hz, MIN_HZ); 
      if(m_isPlaying) { playTone(); }
  };
  void setTone(ENote _note, uint8_t _octave) { setTone(round(NOTE2HZ(_note, _octave))); };

  bool isPlaying() { return m_isPlaying; }
  void stopTone() { 
    noTone(m_pin.m_number); 
    m_isPlaying = false; 
  }
  void playTone(uint32_t _duration = 0) { 
    if(!_duration) {
        tone(m_pin.m_number, m_tone); 
        m_isPlaying = true;
        return;
    }
    tone(m_pin.m_number, m_tone, _duration);
  }
};