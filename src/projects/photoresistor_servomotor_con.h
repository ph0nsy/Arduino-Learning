#pragma once
#include <projects/project.h>
#include <sensors/photoresistor.h>
#include <sensors/servo_180.h>

struct PhotoresistorServomotor_Project : Project {

    uint8_t positions[3] = {90, 70, 50};
    Photoresistor photo;
    Servo180 motor;

    virtual void SetUp() override {
        photo = Photoresistor(A2);
        motor = Servo180(9U, 70U); // attach servo to pin 9
    };

    virtual void Loop() override {
        // Rotates when darkened (assumes [~0,~65])
        float processPhoto = photo.readRaw() / 32.5f; 
        uint8_t pulseIdx = round(processPhoto); // returns 0, 1 or 2
        
        // Interpolate
        float diff = processPhoto - pulseIdx;
        uint8_t result = positions[1];

        // Safeguard
        if ((diff >= 0 && pulseIdx > 1) || (diff <= 0.25 && pulseIdx < 1)){
            result = positions[pulseIdx];
            diff = 0;
        }

        if(diff > 0) {
            result = positions[pulseIdx] * (1 - diff) + positions[pulseIdx + 1] * diff;
        }
        else if(diff < 0) {
            diff = 0.5f + abs(diff);
            result = positions[pulseIdx-1] * (1 - diff) + positions[pulseIdx] * diff;
        }

        motor.moveAgl(result);

        Serial.print(processPhoto);
        Serial.print(" - ");
        Serial.print(diff);
        Serial.print(" - ");
        Serial.print(result);
        Serial.print(" - ");
        Serial.println(pulseIdx);
    };
};