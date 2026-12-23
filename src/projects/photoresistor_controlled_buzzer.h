#pragma once
#include <projects/project.h>
#include <sensors/buzzer_active.h>
#include <sensors/photoresistor.h>

struct PhotoresistorBuzzer_Project : Project {

    // Depends on local, real life parameters
    BuzzerActv buzz;
    Photoresistor photo;

    virtual void SetUp() override {
        photo = Photoresistor(A0);
        buzz = BuzzerActv(8U);
    };

    virtual void Loop() override {
        buzz.setDowntime(photo.readRange(100, 1000));
        buzz.buzzActive();
    };
};