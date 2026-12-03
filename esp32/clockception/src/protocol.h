#pragma once
#include "Arduino.h"
#include <Wire.h>

#define MAXFRAMES 10

struct animation_frame {
    int16_t s;  // Position in steps (gets normalized to 0-2047 after the animation)
    int16_t v;  // steps/s * 100  maxspeed would be 33333, so 32'000 is a good limit
    uint16_t t; // Time in hundredth of a second (up to 65 seconds)
};

struct clock_state {
    int16_t s1;
    int16_t v1;
    int16_t s2;
    int16_t v2;
    uint8_t state1;
    uint8_t state2;
};

enum MotorState {
    IDLE,
    HOMING,
    CUBING,
    CONST_V,
};

struct clock_config {
    int16_t offset1;
    int16_t offset2;
};

class Protocol {
    public:
    Protocol();

    void home(uint8_t address);
    void home();

    void clearFrames();
    void pushFrame(animation_frame &f);
    void sendFrames(uint8_t addr, uint8_t motor);

    void start();
    void start(uint8_t address);

    void getState(uint8_t address, clock_state &cs);
    void getConfig(uint8_t address, clock_config &cc);
    void setConfig(uint8_t address, clock_config &cc);


    private:
    uint8_t * buffer;
    uint16_t numFrames=0;

    void send_with_params(uint8_t addr, uint16_t msg_len, int ans_len);

    void resetWire();
};