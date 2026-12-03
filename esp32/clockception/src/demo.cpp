#include "demo.h"

void softHome(Protocol &protocol) {
    animation_frame a = {0,0,800};
    for (uint8_t addr=8; addr<12; addr++) {
        protocol.clearFrames();
        protocol.pushFrame(a);
        protocol.sendFrames(addr,1);
        protocol.sendFrames(addr,2);
    }
    protocol.start();
}

void singleDemo(Protocol &protocol) {
  protocol.clearFrames();
  animation_frame a = {2048,0,1200};
  protocol.pushFrame(a);
  a.s = -2048;
  protocol.pushFrame(a);
  protocol.sendFrames(9, 1);
  protocol.clearFrames();
  protocol.pushFrame(a);
  a.s = 2048;
  protocol.pushFrame(a);
  protocol.sendFrames(9, 2);
}

void gears(Frame *frame) {
    animation_frame a = {1024, 0, 1000};
    for (int i=0; i<4; i++) {
        int16_t s = (i%2==0 ? 768 : 2048-256);
        float v = ((i/2+i)%2==0)? 200.0f/1e6f : -200.0f/1e6f;
        frame->setTarget(i, s,  (s+512)%2048, v, v);
    }
    frame->optimize();
    frame->send();
    frame->start();    
}

void wobble(Frame *frame) {
    animation_frame a = {1024, 0, 1000};
    for (int i=0; i<4; i++) {
        int j = i<2 ? i : 5-i;
        int16_t s = (512+j*512)%2048;
        float v = 220.0f/1e6f;
        frame->setTarget(i, s,  (s+512)%2048, v, -v);
    }
    frame->optimize();
    frame->send();
    frame->start();    
}
void stars(Frame *frame) {
    animation_frame a = {1024, 0, 1000};
    for (int i=0; i<4; i++) {
        int j = i<2 ? i : 5-i;
        int16_t s = (2048+512-j*512)%2048;
        float v = 220.0f/1e6f;
        frame->setTarget(i, s,  (s+512)%2048, v, -v);
    }
    frame->optimize();
    frame->send();
    frame->start();    
}


void demoxy(Protocol &protocol, int x, int y) {
    uint8_t address = 8+x+2*y;

    int16_t angles[] = {768, 256, -768, -256};
    uint16_t t0 = 1600;

    protocol.clearFrames();
    // M1 
    int v = 200;   // Steps/s
    animation_frame a = 
        {x == 0 ? (int16_t) 768 : (int16_t) 256, 
         (x+y)%2==0 ? (int16_t) (v*100) : (int16_t) (-v*100), 
         t0};
    protocol.pushFrame(a);
    /*
    a.s = ((a.s % 2048)+2048)%2048 + a.v;
    a.t = abs(a.v)*100/v;
    protocol.pushFrame(a);
    /*
    a = {angles[x+2*y], 10000, 800};
    protocol.pushFrame(a);
    a.v = -a.v;
    protocol.pushFrame(a);
    a = {1536,0,10000};
    protocol.pushFrame(a);
    */
    protocol.sendFrames(address,1);

    protocol.clearFrames();
    // M2 
    a = {x == 0 ? (int16_t) -768 : (int16_t) -256, 
        (x+y)%2==0 ? (int16_t) (v*100) : (int16_t) (-v*100), 
        t0};
    protocol.pushFrame(a);
    /*
    a.s = ((a.s % 2048)+2048)%2048 + a.v;
    a.t = abs(a.v)*100/v;
    protocol.pushFrame(a);
    /*
    a = {angles[x+2*y], -10000,800};
    protocol.pushFrame(a);
    a.v = -a.v;
    protocol.pushFrame(a);
    a = {1536,0,10000};
    protocol.pushFrame(a); */
    protocol.sendFrames(address,2);

    protocol.clearFrames();


}

void demo(Protocol &protocol) {
    demoxy(protocol, 0, 0);
    demoxy(protocol, 1, 0);
    demoxy(protocol, 0, 1);
    demoxy(protocol, 1, 1);
}

void squareSmall(Frame *frame) {
    animation_frame a = {1024, 0, 1000};
    for (int i=0; i<4; i++) {
        uint8_t j = (i<2 ? i : 5-i);
        int16_t s = (2048+1024-512*i) % 2048;
        frame->setTarget(j, s,  (s+2048-512)%2048, 0, 0);
    }
    frame->optimize();
    frame->send();
    frame->start();     
}

void squareLarge(Frame *frame) {
    animation_frame a = {1024, 0, 1000};
    for (int i=0; i<4; i++) {
        uint8_t j = (i<2 ? i : 5-i);
        int16_t s = ((1024+256-512*i)%2048+2048)%2024;
        frame->setTarget(j, s,  (s+1024)%2048, 0, 0);
    }
    frame->optimize();
    frame->send();
    frame->start();     
}