#pragma once
#include <projects/project.h>

#include <sensors/led.h>
#include <sensors/buzzer_active.h>
#include <sensors/pushbutton.h>

struct Pushbuttons_LR_LED_Project : Project {

    Pushbutton btn_l, btn_r;
    LED led;
    BuzzerActv buzz;

    virtual void SetUp() override {
        btn_l = Pushbutton(13U);
        btn_r = Pushbutton(12U);
        led = LED(11U);
        buzz = BuzzerActv(8U);
    };

    virtual void Loop() override {
        btn_l.update();
        btn_r.update();

        bool edge = led.getState_Analog() == MAX_ANALOG || led.getState_Analog() == 0;
        
        if(btn_l.getCurrent()){ led.shrink(); }
        if(btn_r.getCurrent()){ led.grow(); }

        edge &= led.getState_Analog() == MAX_ANALOG || led.getState_Analog() == 0;
        if (edge){ buzz.buzzActive(); }
        
        delay(50);
    };
};