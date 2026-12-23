#pragma once
#include <rgb.h>
#include <hashmap.h>
#include <sensors/led.h>

struct LED_RGB {
  LED_RGB() = default;
  LED_RGB (uint8_t _pinR, uint8_t _pinG, uint8_t _pinB, RGB _initialColor) {
    attach(_pinR, _pinG, _pinB, _initialColor);
  }
  
  void attach (uint8_t _pinR, uint8_t _pinG, uint8_t _pinB, RGB _initialColor) {
    leds.put("r", LED(_pinR, _initialColor.r));
    leds.put("g", LED(_pinG, _initialColor.g));
    leds.put("b", LED(_pinB, _initialColor.b));
  }

  int getChannel(const char* _chnl, bool bReadAnalog = true) { 
    return bReadAnalog 
    ? leds.get(_chnl).getState_Analog() 
    : leds.get(_chnl).getState_Digital();
  }

  void setColorChannel(const char* _chnl, int _val) { 
    leds.get(_chnl).setLED_Analog(_val);
  }
  void toggleLED(const char* _chnl) {  
    leds.get(_chnl).toggleLED();
  }

private:
  Map<LED> leds = init<LED>(4);
};
