#pragma once
#include <Arduino.h>

#define MAX_POTMTR 1023.f
#include <pin.h>

struct Potentiometer {
private:
    Pin m_pin;
public:
    Potentiometer() = default;    
    Potentiometer(uint8_t _pin) { attach(_pin); }

    void attach(uint8_t _pin) { m_pin = Pin(_pin, INPUT); }

    int readRaw(){ return analogRead(m_pin.m_number); }

    #ifdef MAX_VOLTAGE // Should be defined on main
    #define POT2VOLTAGE MAX_VOLTAGE/MAX_POTMTR
    int readVoltage() { return readRaw() * POT2VOLTAGE; }
    #endif
    
    // Include `rgb.h` before including `potentiometer.h`
    #ifdef MAX_COLOR 
    #define POT2CLR MAX_COLOR/MAX_POTMTR
    int readColor() { return readRaw() * POT2CLR; }
    #endif

    // Include `buzzer.h` before including `potentiometer.h`
    #if defined(MAX_BUZZ) && defined(MIN_BUZZ) 
    #define POT2BUZZ (MAX_BUZZ - MIN_BUZZ)/MAX_POTMTR
    int readBuzzer() { return readRaw() * POT2BUZZ; }
    #endif
};