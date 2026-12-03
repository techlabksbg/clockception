#include "cubic.h"
#include <Arduino.h>

Cubic::Cubic() {
    c = new float[4];
    if (!c) {
        while(1) {
            Serial.println("Could not allocate memory for Cubic");
            delay(1000);
        }
    }
}
Cubic::~Cubic() {
    delete[] c;
}

Cubic::Cubic(int _s0, float _v0, int _s1, float _v1, unsigned long _t1) {
    set(_s0, _v0, _s1, _v1, _t1);
}

void Cubic::copy(Cubic &cubic) {
    s0 = cubic.s0;
    v0 = cubic.v0;
    s1 = cubic.s1;
    v1 = cubic.v1;
    t1 = cubic.t1;
    c[0] = cubic.c[0];
    c[1] = cubic.c[1];
    c[2] = cubic.c[2];
    c[3] = cubic.c[3];
}

void Cubic::set(int _s0, float _v0, int _s1, float _v1, unsigned long _t1) {
    s0 = _s0;
    v0 = _v0;
    s1 = _s1;
    v1 = _v1;
    t1 = _t1;
    //  let cubic = [(v0+v1)/t1/t1 + 2*(s0-s1)/t1/t1/t1,  (-v1-2*v0)/t1+3*(s1-s0)/t1/t1, v0, s0];
    float ti = 1.0f/t1;
    c[0] = (v0+v1)*ti*ti + 2.0f*(s0-s1)*ti*ti*ti;
    c[1] = (-v1-2*v0)*ti+3*(s1-s0)*ti*ti;
    c[2] = v0;
    c[3] = (float) s0;
}

float Cubic::s(float t) {
    if (t<t1) {
        return ((t*c[0] + c[1])*t + c[2])*t + c[3];
    } else {
        return s1+v1*(t-t1);
    }
}

float Cubic::vmax() {
    float vm = max(abs(v0), abs(v1));
    if (c[0]==0) return vm;  // v is linear, max at borders
    float tm = -c[1]/(3.0f*c[0]);
    //Serial.printf("vmax: tm/t1 = %f\n",tm/t1);
    if (tm>=0 && tm<t1) {
        vm = max(abs(v(tm)),vm);
        //Serial.printf("  -> v(tm)=%f\n", v(tm)*1e6f);
    }
    return vm;
}

float Cubic::tmin() {
    float tmin = 1e4f;   // 10ms
    float tmax = 2e7f;   // 20s
    for (int i=0; i<10; i++) {
        float t = (tmin+tmax)/2;
        set(s0, v0, s1, v1, t);
        float vm = vmax();
        if (vm>VMAX) {
            tmin = t;
        } else {
            tmax = t;
        }
        if (abs(vm/VMAX-1)<0.001) return t1;
        //Serial.printf("with t1=%f we have vmax=%f at VMAX=%f,  with v0=%f, v1=%f\n", t1/1e6f, vm*1e6f, VMAX*1e6f, v0, v1);
    }
    return t1;
}

float Cubic::v(float t) {
    if (t>t1) {
        return v1;
    }
    return (3.0f*t*c[0] + 2.0f*c[1])*t + c[2];
}


void Cubic::show() {
    Serial.printf("Cubic s0=%d, s1=%d,  v0=%f, v1=%f\n",s0, s1, v0*1e6f, v1*1e6f);
}