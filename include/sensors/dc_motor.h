#pragma once
#include <Arduino.h>
#include <pin.h>
#include <hashmap.h>

#define MIN_DC_SPEED 92 // Can change depending on motor and manufacturer 

// Assumes L293D controller is being used
struct MotorDC {
private:
  Map<Pin> m_pins = init<Pin>(4);

public:
  MotorDC() = default;
  ~MotorDC() = default;
  MotorDC(uint8_t _spdPin, uint8_t _ctrClkwsPin, uint8_t _clkwsPin) {
    attach(_spdPin, _ctrClkwsPin, _clkwsPin);
  };

  void attach(uint8_t _spdPin, uint8_t _ctrClkwsPin, uint8_t _clkwsPin) {
    // Pin 1 on the controller chip
    m_pins.put("speed", Pin(_spdPin));
    // Pin 7 on the controller chip
    m_pins.put("clkws", Pin(_clkwsPin));
    // Pin 2 on the controller chip
    m_pins.put("ctrClkws", Pin(_ctrClkwsPin));

    // Expected Power Supply Module usage
    // Pin 4 on the controller chip goes to the ground
    // Pin 8 on the controller chip goes to the voltage
    // Pins 3 and 6 on the controller chip goes to the motor 
  };
  
  void setDirection(bool _clockwise) { 
    digitalWrite(m_pins.get("clkws").m_number, _clockwise ? HIGH : LOW);
    digitalWrite(m_pins.get("ctrClkws").m_number, _clockwise ? LOW : HIGH);
  };

  uint8_t getSpeed() { return analogRead(m_pins.get("speed").m_number); };
  bool isSpinning() { return getSpeed() > MIN_DC_SPEED; };
  void setSpeed(uint8_t _spd) {
    if(_spd == 0) { 
      analogWrite(m_pins.get("speed").m_number, 0);
      return; 
    }
    // Give it a start up push for low speeds
    if(getSpeed() <= MIN_DC_SPEED) {
        analogWrite(m_pins.get("speed").m_number, (uint8_t)(0-1));
        delay(25);
    }
    analogWrite(m_pins.get("speed").m_number, max(MIN_DC_SPEED, _spd));
  };
};