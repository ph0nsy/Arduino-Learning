#pragma once
#include <Arduino.h>
#include <Servo.h>

#define STOP_VAL 90
#define MAX_SPEED 90
#define STOP_MICRO_VAL 1500
#define MAX_MICRO_SPEED 500 // This can be higher, since there might be manufacturers
                            // that use [1000, 1500, 2000] and others [700, 1500, 2300]

struct Servo360 {
private:
    Servo m_motor;
    uint8_t m_speed = 80; // Continuous rotation
    uint16_t m_micro_speed = 0;

public:
    Servo360() = default;
    Servo360(uint8_t _pin, uint8_t _spd) { attach(_pin, _spd); }
    ~Servo360(){ m_motor.detach(); }

    void attach(uint8_t _pin, uint8_t _spd) {
        m_motor.attach(_pin); 
        setMotorSpd(_spd);
    }

    void stop() { m_motor.write(STOP_VAL); }
    void rotate() { m_motor.write(STOP_VAL - m_speed); }
    void rotateOpposite() { m_motor.write(STOP_VAL + m_speed); }
    void rotateClckws() { m_motor.writeMicroseconds(STOP_MICRO_VAL - m_micro_speed); }
    void rotateCtrClckws() { m_motor.writeMicroseconds(STOP_MICRO_VAL + m_micro_speed); }

    uint16_t getCurrSpd() { return m_motor.read(); }
    void overrideCurrSpd(uint8_t _spd) { m_motor.write(_spd); }
    void overrideCurrSpdMc(uint16_t _spd) { m_motor.writeMicroseconds(_spd); }

    void setMotorSpd(uint8_t _spd) {
        m_speed = _spd > 0 
            ? _spd < MAX_SPEED 
            ? _spd : MAX_SPEED : 0; 
        m_micro_speed = MAX_MICRO_SPEED * ((float)(_spd / MAX_SPEED));
        m_micro_speed = m_micro_speed > 0 
            ? m_micro_speed < MAX_MICRO_SPEED 
            ? m_micro_speed : MAX_MICRO_SPEED : 0; 
    }
};