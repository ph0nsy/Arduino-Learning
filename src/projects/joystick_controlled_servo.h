#pragma once
#include <projects/project.h>
#include <sensors/joystick.h>
#include <sensors/servo_180.h>

struct JoystickServo_Project : Project {

    int pos[3] = { 60, 90, 120 };
    Joystick js;
    Servo180 motor;
    
    virtual void SetUp() override {
        js = Joystick(A0, A1, 2U);      
        motor = Servo180(8U, pos[1]);
    };

    virtual void Loop() override {
        int oX = js.getNormalizedOX() * (pos[2] - pos[1]);
        int oY = js.getNormalizedOY() * (pos[0] - pos[1]);
        int result = pos[1] + oX + oY;        
        motor.moveAgl(result);//js.getVectorAngle(true));
    };
};