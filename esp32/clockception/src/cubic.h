#pragma once

#define VMAX (1.0f/3000.0f)


class Cubic {
    public:
    Cubic();
    ~Cubic();
    Cubic(int s0, float v0, int s1, float v1, unsigned long t1);

    void copy(Cubic &cubic);

    void set(int s0, float v0, int s1, float v1, unsigned long t1);

    unsigned long t1;
    int s0,s1;
    float v0, v1;

    float s(float t);
    float v(float t);

    float vmax();   // maximal absolute speed in [0,t1]
    float tmin();   // minimal t1, s.t. vmax<=VMAX

    void show();

    private:
    float *c;
};