#include "protocol.h"

Protocol::Protocol() {
    buffer = (u_int8_t *) malloc(sizeof(u_int8_t)*MAXFRAMES*6+4);
    if (!buffer) {
        while (1) {
            Serial.println("Could not allocate buffer.");
            delay(1000);
        }
    }
    clearFrames();
}

void Protocol::clearFrames() {
    numFrames = 0;
}
void Protocol::pushFrame(animation_frame &f) {
    if (numFrames<MAXFRAMES) {
        memcpy(buffer+1+numFrames*sizeof(animation_frame), (void *)&f, sizeof(animation_frame));
        numFrames++;
    }
}
void Protocol::sendFrames(uint8_t addr, uint8_t motor) {
    buffer[0]=motor;
    send_with_params(addr, numFrames*sizeof(animation_frame)+1, 0);
}


void Protocol::start(uint8_t address) {
    buffer[0] = 3;
    numFrames = 0;
    send_with_params(address, 1, 0);
}
void Protocol::start() {
    start(0);   // 0 is broadcast address
}



void Protocol::getState(uint8_t address, clock_state &cs) {
    buffer[0] = 4;
    send_with_params(address, 1, sizeof(clock_state));
    memcpy(&cs, buffer, sizeof(clock_state));
    //Serial.printf("Cstate s1=%d, v1=%d,   s2=%d, v2=%d,   state1=%d, state2=%d\n", cs.s1, cs.v1, cs.s2, cs.v2, cs.state1, cs.state2);
}

void Protocol::getConfig(uint8_t address, clock_config &cc) {
    buffer[0] = 5;
    send_with_params(address, 1, sizeof(clock_config));
    memcpy(&cc, buffer, sizeof(clock_state));
    Serial.printf("[%d] Config o1=%d, o2=%d\n", address, cc.offset1, cc.offset2);
}

void Protocol::setConfig(uint8_t address, clock_config &cc) {
    buffer[0] = 6;
    memcpy(buffer+1, &cc, sizeof(clock_state));
    send_with_params(address, 1+sizeof(clock_config),0);
    Serial.printf("[%d] Sent Config o1=%d, o2=%d\n", address, cc.offset1, cc.offset2);
}


void Protocol::home() {
    home(0);  // 0 is broadcast address
}
void Protocol::home(u_int8_t addr) {
    numFrames = 0;
    buffer[0] = 0;
    send_with_params(addr, 1, 0);
}

void Protocol::resetWire() {
    delay(1);         // a delay might help a little, I don't know
    Wire.end();
    delay(1);
    Wire.begin();
    delay(1);
}

void Protocol::send_with_params(uint8_t addr, uint16_t msg_len, int ans_len) {
  //Serial.printf("Sending command %d to address 0x%x numparams=%d, numresult=%d\nParams: ", command, address, num_params, num_result);
  //Serial.printf("[-> %d] ",addr);
  for (u_int8_t i=0; i<msg_len; i++) {
    //Serial.printf("%d ",buffer[i]);
  }
  //Serial.println();


  Wire.beginTransmission(addr);
  for (u_int16_t i=0; i<msg_len; i++) {
    Wire.write(buffer[i]);
  }
  uint8_t error = Wire.endTransmission();
  if (error!=0) {
    Serial.printf("Error %d. Could not send to address %d, resetting Wire\n", error, addr);
    resetWire();
    return;
  }
  delay(1);


  if (ans_len>0) {
    int bytesRead = Wire.requestFrom((int)addr, ans_len);
    if (bytesRead != ans_len) {
        Serial.printf("Error, request from address %d, returns %d instead of %d bytes\n", addr, bytesRead, ans_len);
        return;
    }
    //Serial.printf("%d Result bytes: ", ans_len);
    int numread = 0;
    for (u_int8_t i=0; i<ans_len; i++) {
      if (Wire.available()) {
        numread++;
        u_int8_t v = Wire.read();
        buffer[i] = v;
        //Serial.printf("%d ", v);
      }
    }
    //Serial.print(" bytes read: ");
    //Serial.println(numread);
  }

}