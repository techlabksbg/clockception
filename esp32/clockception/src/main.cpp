#include <Arduino.h>
#include <Wire.h>
#include "protocol.h"
#include "demo.h"
#include "frame.h"

// ESP32 Standard pins:
// SDA GPIO 21
// SCL GPIO 22



u_int8_t addresses[] = {8,9,10,11};
Protocol protocol;
Frame *frame;

void setup() {
  Wire.begin();
  Serial.begin(115200);
  delay(1000);
  frame = new Frame(addresses, 4, protocol);
  //protocol.home();
}

int i=0;
void loop() {
  delay(1000);
  //Serial.println("Doing nothing");
  if (Serial.available()) {
    char r = Serial.read();
    while (Serial.available()) {
      Serial.read();
      delay(1);
    }
    if (r=='z') {
      protocol.home();
    } else if (r=='h') {
      softHome(protocol);
    } else if (r=='q') {
      squareSmall(frame);
    } else if (r=='Q') {
      squareLarge(frame);
    } else if (r=='g') {
      gears(frame);
    } else if (r=='s') {
      stars(frame);
    } else if (r=='w') {
      wobble(frame);
    } else if (r=='d') {
      demo(protocol);
      //singleDemo(protocol);
      delay(1000);
      protocol.start();
    }
  }
  
  switch(i) {
    case 0:
      protocol.home();
    case 20:
    case 28:    
    case 45:
      squareSmall(frame);
      break;
    case 24:
    case 65:
      squareLarge(frame);
      break;
    case 30:
    case 85:
      gears(frame);
      break;
    case 50:
    case 110:
      stars(frame);
      break;
    case 70:
      wobble(frame);
      break;
    case 95:
      softHome(protocol);
      break;
  }

  /*clock_state cs;
  protocol.getState(8+i%4, cs);  
  Serial.printf("[%d]\tstate s1=%d,\tv1=%d,\ts2=%d,\tv2=%d,\tstate1=%d,\tstate2=%d\n", 8+i%4, cs.s1, cs.v1, cs.s2, cs.v2, cs.state1, cs.state2);
  */
  i=(i+1)%120;
}