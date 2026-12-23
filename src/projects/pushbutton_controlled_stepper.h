#pragma once
#include <projects/project.h>

#include <sensors/pushbutton.h>
#include <sensors/stepper_motor.h>

struct Pushbutton_Stepper_Project : Project {

    Pushbutton btn;
    uint32_t step_per_revolution = 2048, rpm = 10; // revolutions per minute
    uint8_t pins[4] = { 8U, 9U, 10U, 11U };
    Stepper mystpr = initStepper(step_per_revolution, pins[0], pins[1], pins[2], pins[3], rpm);
    
    short int direction = 1;

    virtual void SetUp() override {
        btn = Pushbutton(7U);
    };

    virtual void Loop() override {
        btn.update();
        if(btn.released()) { direction *= -1; }

        mystpr.step(direction);
    };
};