#pragma once
#include <Arduino.h>

#include <hashmap.h>
#include <sensors/pushbutton.h>

#define DEADZONE 0.15f
#define AXIS_MIDPOINT 500.f
#define MAX_AXIS 1023.f

struct Joystick {
private:
    Map<Pin> pins = init<Pin>(2);
    Pushbutton swBtn;

public:
    Joystick() = default;
    Joystick(uint8_t _pinOX, uint8_t _pinOY, uint8_t _pinSw) { 
        attach(_pinOX, _pinOY, _pinSw); 
    };

    void attach(uint8_t _pinOX, uint8_t _pinOY, uint8_t _pinSw) {
        pins.put("vrx", Pin(_pinOX, INPUT)); // treated as potentiometer
        pins.put("vry", Pin(_pinOY, INPUT)); // treated as potentiometer

        swBtn = Pushbutton(_pinSw);
    };

    int getOX() { return analogRead(pins.get("vrx").m_number); };
    int getOY() { return MAX_AXIS - analogRead(pins.get("vry").m_number); }; // inverted to point to a more natural place

    float getNormalizedOX() { 
        int centered = getOX() - AXIS_MIDPOINT; 
        float norm = centered / AXIS_MIDPOINT;

        if (abs(norm) <= DEADZONE) { return 0; }
        if (norm > 1) { return 1; }
        if (norm < -1) { return -1; }
        return norm;
    };
    float getNormalizedOY() { 
        int centered = getOY() - AXIS_MIDPOINT; 
        float norm = centered / AXIS_MIDPOINT;

        if (abs(norm) <= DEADZONE) { return 0; }
        if (norm > 1) { return 1; }
        if (norm < -1) { return -1; }
        
        return norm;
    };
    float getVectorAngle(bool useDeg = false){
        float oX = getNormalizedOX();
        float oY = getNormalizedOY();       
        if(oX == 0 && oY == 0) { return 0; }

        // Using law of sines
        float result = asin(oY/sqrtf(pow(oX, 2) + pow(oY, 2)));
        // using full 180 degree range
        if(oX < 0) { result = (oY < 0 ? -PI : PI) - result; }

        if(useDeg) { return result * RAD_TO_DEG; }
        return result;
    }
    int getSwitch() { swBtn.update(); return swBtn.getCurrent(); };
};