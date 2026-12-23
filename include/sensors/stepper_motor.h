#pragma once
#include <Arduino.h>
#include <Stepper.h>

// Assumes ULN2003 driver
inline Stepper initStepper(int _steps, 
    uint8_t _in1, uint8_t _in2, 
    uint8_t _in3, uint8_t _in4, 
    uint32_t _spd = 0)
{
    // The coil sequence needed for smooth rotation is: 
    // in1 -> in3 -> in2 -> in4 
    //
    // rather than:
    // in1 -> in2 -> in3 -> in4
    Stepper temp_stpr = Stepper(_steps, _in1, _in3, _in2, _in4);
    if(_spd > 0) { temp_stpr.setSpeed(_spd); }
    return temp_stpr;
}