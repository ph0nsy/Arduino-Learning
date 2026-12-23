#pragma once
#include <projects/project.h>
#include <sensors/joystick.h>
#include <sensors/dc_motor.h>

struct JoystickDC_Project : Project {

    int speedRange[2] = { 90, 255 };
    Joystick js;
    MotorDC motor;
    
    virtual void SetUp() override {
        js = Joystick(A1, A0, 8U);      
        motor = MotorDC(5U, 3U, 4U);
    };

    virtual void Loop() override {
        float rawOY = js.getNormalizedOY();
        float rawOY2 = js.getOY();
        int oY = rawOY * (speedRange[1] - speedRange[0]) + speedRange[0];
        motor.setDirection(js.getNormalizedOX() > 0);
        motor.setSpeed(rawOY > 0 ? oY : 0);
    };
};