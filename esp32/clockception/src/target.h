#pragma once
#include <Arduino.h>
#include "cubic.h"
#include "protocol.h"

class Target {
    public:
    // Speeds in ticks/us, times in us 
    Target(uint8_t addr, int s1, int s2, float v1, float v2);
    ~Target();
    void set(int s1, int s2, float v1, float v2);

    float getMinT(Protocol &protocol);

    Cubic *bestc1;
    Cubic *bestc2;


    private:

    uint8_t addr;
    int s1, s2;
    float v1, v2;

};