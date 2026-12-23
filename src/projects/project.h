#pragma once
#define MAX_VOLTAGE 5.f
#define BAUD_RATE 9600  // Baud Rate (bits/sec)
#define DELAY 500

struct Project {
    Project() = default;
    virtual void SetUp();
    virtual void Loop();    
};
