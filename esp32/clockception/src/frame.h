#pragma once
#include <Arduino.h>
#include "protocol.h"
#include "target.h"

class Frame {
    public:
    Frame(uint8_t *addrs, int numAddrs, Protocol &protocol);
    ~Frame();

    // speeds in ticks/us
    void setTarget(int i, int s1, int s2, float v1, float v2);
    void optimize();
    void send();
    void start();

    private:
    Protocol *protocol;
    uint8_t *addrs;
    int numAddrs;
    Target **targets;
    float tmax;
};