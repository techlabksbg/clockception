#include "frame.h"


Frame::Frame(uint8_t *_addrs, int _numAddrs, Protocol &_protocol) {
    addrs = _addrs;
    numAddrs = _numAddrs;
    protocol = &_protocol;
    targets = new Target*[numAddrs];
    for (int i=0; i<numAddrs; i++) {
        targets[i] = new Target(addrs[i], 0,0,0,0);
    }
}

Frame::~Frame() {
    for (int i=0; i<numAddrs; i++) {
        delete targets[i];
    }
    delete[] targets;
}

void Frame::setTarget(int i, int s1, int s2, float v1, float v2) {
    targets[i]->set(s1,s2, v1, v2);
}

void Frame::optimize() {
    tmax = 0;
    for (int i=0; i<numAddrs; i++) {
        float t = targets[i]->getMinT(*protocol);
        if (t>tmax) {
            tmax = t;
        }
    }
}

void Frame::send() {
    animation_frame a = {0,0,(uint16_t) (tmax/1e4f)};
    for (int i=0; i<numAddrs; i++) {
        a.s = targets[i]->bestc1->s1;
        a.v = targets[i]->bestc1->v1*1e8f;
        //Serial.printf("Sending target s=%d, v=%d, t=%d to %d M1\n",a.s, a.v, a.t, addrs[i]);
        protocol->clearFrames();
        protocol->pushFrame(a);
        protocol->sendFrames(addrs[i], 1);
        a.s = targets[i]->bestc2->s1;
        a.v = targets[i]->bestc2->v1*1e8f;
        //Serial.printf("Sending target s=%d, v=%d, t=%d to %d M2\n",a.s, a.v, a.t, addrs[i]);
        protocol->clearFrames();
        protocol->pushFrame(a);
        protocol->sendFrames(addrs[i], 2);
    }
}

void Frame::start() {
    protocol->start();
}