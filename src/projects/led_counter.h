#pragma once
#include <projects/project.h>
#include <sensors/led.h>

#define LED_COUNT 4
#define DELAY_NEXT 2000

struct CounterLED_Project : Project {

    int count = 0;
    uint8_t ledPins[LED_COUNT] = { 11U, 10U, 9U, 8U };
    LED leds[LED_COUNT];

    virtual void SetUp() override {
        for(uint8_t i = 0; i < LED_COUNT; i++) { 
            leds[i] = LED(ledPins[i]); 
        }
    };

    virtual void Loop() override {
        count++;
        count = count <= 0 ? 0 : count >= 1 << LED_COUNT ? 0 : count;

        for(uint8_t i = 0; i < LED_COUNT; i++) {
            leds[i].setLED_Digital(count & (1 << i));  // Parse into bit
        }

        delay(DELAY_NEXT);
    };
};