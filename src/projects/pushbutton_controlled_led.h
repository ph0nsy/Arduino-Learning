#pragma once
#include <projects/project.h>

#include <sensors/led.h>
#include <sensors/pushbutton.h>

struct PushbuttonLED_Project : Project {

    Pushbutton btn;
    LED led;
    
    virtual void SetUp() override {
        btn = Pushbutton(12U);        
        led = LED(8U);
    };

    virtual void Loop() override {
        btn.update();
        if(btn.released()){ led.toggleLED(); }
    };
};