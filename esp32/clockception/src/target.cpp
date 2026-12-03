#include "target.h"
#include "protocol.h"
#include "cubic.h"


Target::Target(uint8_t _addr, int _s1, int _s2, float _v1, float _v2) {
    addr = _addr;
    bestc1 = new Cubic();
    bestc2 = new Cubic();
    set(s1,s2, v1,v2);
}

void Target::set(int _s1, int _s2, float _v1, float _v2) {
    s1 = _s1;
    s2 = _s2;
    v1 = _v1;
    v2 = _v2;
   //Serial.printf("Target set to s1=%d, s2=%d,  v1=%f, v2=%f\n",s1, s2,  v1*1e6f, v2*1e6f);
}

Target::~Target() {
    delete bestc1;
    delete bestc2;
}

float Target::getMinT(Protocol &protocol) {
    clock_state cs;
    protocol.getState(addr, cs);
    cs.s1 = ((cs.s1 % 2048)+2048)%2048;
    cs.s2 = ((cs.s2 % 2048)+2048)%2048;
    //Serial.printf("[%d] Target::getMinT state s1=%d, s2=%d, v1=%d, v2=%d    target: s1=%d, s2=%d, v1=%f, v2=%f\n", addr, cs.s1, cs.s2, cs.v1, cs.v2,  s1, s2, v1*1e6f, v2*1e6f);
    float tbest = 1e8f;
    for (int perm=0; perm<2; perm++) {
        float tmin1=1e8f, tmin2=1e8f;  // 100s
        Cubic c1, c2, c;
        for (int off=-1; off<2; off++) {
            if (perm==0) {
                c.set(cs.s1, cs.v1/1e8f, s1+off*2048, v1, 1000);  // Way too fast (1 ms)
                //c.show();
                float t = c.tmin();
                if (t<tmin1) {
                    c1.copy(c);
                    tmin1 = t;
                }
                c.set(cs.s2, cs.v2/1e8f, s2+off*2048, v2, 1000);  // Way too fast (1 ms)
                t = c.tmin();
                if (t<tmin2) {
                    c2.copy(c);
                    tmin2 = t;
                }
            } else {
                c.set(cs.s1, cs.v1/1e8f, s2+off*2048, v2, 1000);  // Way too fast (1 ms)
                float t = c.tmin();
                if (t<tmin1) {
                    c1.copy(c);
                    tmin1 = t;
                }
                c.set(cs.s2, cs.v2/1e8f, s1+off*2048, v1, 1000);  // Way too fast (1 ms)
                t = c.tmin();
                if (t<tmin2) {
                    c2.copy(c);
                    tmin2 = t;
                }
            }
        }
        float tmax = max(tmin1, tmin2);
        //Serial.printf("perm=%d -> tmax=%f\n", perm, tmax);
        if (perm==0) {
            bestc1->copy(c1);
            bestc2->copy(c2);
            tbest = tmax;
        } else {
            if (tmax < tbest) {
                bestc1->copy(c1);
                bestc2->copy(c2);
                tbest = tmax;
            }
        }
    }
    return tbest;
}