#pragma once
#include <projects/project.h>
#include <sensors/joystick.h>
#include <sensors/dc_motor.h>

#define STEP 10
#define THRESHOLD 90

struct PushbuttonsDC_Project : Project {

    Pushbutton btn_l, btn_r;
    MotorDC motor;
    short int rot = 0;

    virtual void SetUp() override {
        btn_l = Pushbutton(9U);
        btn_r = Pushbutton(10U);      
        motor = MotorDC(5U, 3U, 4U);
    };

    virtual void Loop() override {
        btn_l.update();
        btn_r.update();
        if (btn_l.pressed()) { rot -= rot-STEP < THRESHOLD ? 0 : STEP; }
        if (btn_r.pressed()) { rot += rot-STEP > THRESHOLD ? 0 : STEP; }
        motor.setDirection(abs(rot));
        //motor.setSpeed();
    };
};