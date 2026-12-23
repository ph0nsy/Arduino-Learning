#pragma once
#include <projects/project.h>

#include <rgb.h>
#include <sensors/led.h>
#include <sensors/potentiometer.h>

struct PotentiometerLED_Project : Project {

    LED led;
    Potentiometer potm;

    virtual void SetUp() override {
        led = LED(6U);
        potm = Potentiometer(A2);
    };

    virtual void Loop() override {
        led.setLED_Analog(potm.readColor());
        delay(DELAY);
    };
};