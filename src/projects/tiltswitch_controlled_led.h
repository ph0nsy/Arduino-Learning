#pragma once
#include <projects/project.h>

#include <sensors/led.h>

struct TiltSwch_LEDs_Project : Project {

    LED led_r, led_g;
    Pin pin;    

    virtual void SetUp() override {
        led_r = LED(9U);
        led_g = LED(10U);
        pin = Pin(4U, INPUT_PULLUP);
    };

    virtual void Loop() override {
        if(digitalRead(pin.m_number)) {
            led_r.setLED_Digital(LOW);
            led_g.setLED_Digital(HIGH);
        }
        else {
            led_r.setLED_Digital(HIGH);
            led_g.setLED_Digital(LOW);
        }
        delay(50);
    };
};