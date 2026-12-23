#pragma once
#include <projects/project.h>

#include <sensors/led_rgb.h>

struct RGB_LED_Project : Project {

    String msg[3] = {"R: "," - G: "," - B: "};
    LED_RGB led;
    
    virtual void SetUp() override {
        led = LED_RGB(A0, A1, A2, RGB());
    };

    virtual void Loop() override {
        Serial.print(msg[0]);
        while (Serial.available() == 0) { }
        led.setColorChannel("r", Serial.parseInt());
        Serial.print(led.getChannel("r"));
        
        Serial.print(msg[1]);
        while (Serial.available() == 0) { }
        led.setColorChannel("g", Serial.parseInt());
        Serial.print(led.getChannel("g"));

        Serial.print(msg[2]);
        while (Serial.available() == 0) { }
        led.setColorChannel("b", Serial.parseInt());
        Serial.println(led.getChannel("b"));
    };
};