#pragma once
#include <projects/project.h>

#include <sensors/buzzer_active.h>
#include <sensors/potentiometer.h>

struct PotentiometerBuzzer_Project : Project {
    
    BuzzerActv buzz;
    Potentiometer potm;

    virtual void SetUp() override {
        buzz = BuzzerActv(8U);
        potm = Potentiometer(A0);
    };

    virtual void Loop() override {
        int frequencyDelay = potm.readBuzzer() + MIN_BUZZ;
        buzz.setDowntime(frequencyDelay);
        buzz.buzzActive();
    };
};