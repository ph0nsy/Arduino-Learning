#pragma once
#include <Arduino.h>
#include <Servo.h>

#define MAX_ANGLE 180 // Can be lower (160~170) or higher (~270) depending on manufacturers

struct Servo180 {
private:
    Servo m_motor;
    uint8_t m_ini_pos = 0;

public:
    Servo180() = default;
    Servo180(uint8_t _pin, uint8_t _iniAngle) { attach(_pin, _iniAngle); }
    ~Servo180(){ m_motor.detach(); }

    void attach(uint8_t _pin, uint8_t _ini = 0) {
        m_motor.attach(_pin); 
        m_ini_pos = _ini;
        setInitialPosAgl(m_ini_pos);
    }

    void setInitialPosAgl(uint8_t _ini) { 
        m_ini_pos = _ini > 0 
            ? _ini < MAX_ANGLE 
            ? _ini : MAX_ANGLE : 0; 
    }
    void setInitialPosRad(float _ini) { setInitialPosAgl((uint8_t)(RAD_TO_DEG * _ini)); }

    uint8_t getCurrAngle() { return m_motor.read(); }
    float getCurrRad() { return (float)(RAD_TO_DEG * getCurrAngle()); }
    
    void moveAgl(uint8_t _angle) { 
        m_motor.write(_angle > 0 
            ? _angle < MAX_ANGLE 
            ? _angle : MAX_ANGLE : 0); 
    }
    void moveRad(float _rad) { moveAgl((uint8_t)(RAD_TO_DEG * _rad)); }
    void resetPos() { moveAgl(m_ini_pos); }
};