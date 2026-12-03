#include "clock.h"
#include <Wire.h>
#include "parser.h"
#include "animation.h"

i2c_state state = IDLE;
uint8_t buffer[6*MAXFRAMES+4];  // Buffer for I2C communication
uint8_t buflen = 0; // Length of valid buffer

void i2c_request_handler() {
  //Serial.print(buflen);
  //Serial.print(" bytes: ");
  for (int i=0; i<buflen; i++) {
    Wire.write(buffer[i]);
    //Serial.print(buffer[i]);
    //Serial.print(' ');
  }
  //Serial.println();
  state = IDLE;
}

void i2c_receive_handler(int numBytes) {
  for (int i=0; i<numBytes; i++) {
    if (Wire.available()) {
      buffer[i] = Wire.read();
    }
  }
  buflen = numBytes;
  state = COMMAND;
}



void Clock::begin(Config *_config, uint8_t *pins1, uint8_t *pins2) {
    config = _config;
    // Set up motors
    m1 = new CubicStepper();
    m2 = new CubicStepper();
    m1->begin(pins1, true); // invert the first motor, so both turn left
    m1->id = 1;
    m2->begin(pins2, false);
    m2->id = 2;

    // Set up I2C Link
    Wire.begin(config->address);
    Wire.setWireTimeout(1000); // 1ms timeout
    TWAR |= 1;  // Enable listening to I2C-Broadcast Address 0
    Wire.onReceive(i2c_receive_handler);
    Wire.onRequest(i2c_request_handler);

    home();
}

void Clock::demoProg() {
    if ((m2->getState()==m2->CONST_V || m2->getState()==m2->IDLE) && (m1->getState()==m1->CONST_V || m1->getState()==m1->IDLE)) {
        m2->getAnimation()->clear();
        m1->getAnimation()->clear();
        Animation::keyframe f;
        f.s = 2048+512;
        f.v = 15000;
        f.t = 15000;
        m2->getAnimation()->push(f);
        f.s = -2048+512;
        f.v = -15000;
        m1->getAnimation()->push(f);

        f.s = -2048;
        f.v = 0;
        f.t = 15000;
        m2->getAnimation()->push(f);
        m1->getAnimation()->push(f);
        start();
    } 
}

void Clock::loop(UserChoice userChoice) {
    if (userChoice==Demo) {
        demoMode = true;
    }
    if (userChoice==Zero) {
        home();
    }

    // Check on motors
    m1->loop();
    m2->loop();

    // Check I2C-Commands
    if (state == COMMAND) {
        state = IDLE;
        parseCommand(*this);
    }
   
    // Demo mode ? 
    if (demoMode) demoProg();
}

void Clock::home() {
    int zero1 = config->offset_m1;
    int zero2 = 1024+config->offset_m2;
    m1->home(zero1);
    m2->home(zero2);
}

// Sets stored positions and speed (if set previously)
void Clock::start() {
    Serial.println("Starting animation");
    m1->start();
    m2->start();
}

void Clock::setAnimationData() {
    Animation *animation;
    if (buffer[0]==1) {
        if (m1->getState()==CubicStepper::HOMING) return;
        animation = m1->getAnimation();
    } else if (buffer[0]==2) {
        if (m2->getState()==CubicStepper::HOMING) return;
        animation = m2->getAnimation();
    } else {
        Serial.println("Bad command");
    }
    animation->clear();
    
    for (uint8_t s=1; s<buflen; s+=sizeof(Animation::keyframe)) {        
        Animation::keyframe *frame = ((Animation::keyframe *)(buffer+s));
        Serial.print("s = ");
        Serial.print(frame->s);
        Serial.print(",  v = ");
        Serial.print(frame->v);
        Serial.print(",  t = ");
        Serial.println(frame->t);
        animation->push(*((Animation::keyframe *)(buffer+s)));
    }
}

void Clock::setConfig() {
    struct message {
        uint16_t offset_m1;
        uint16_t offset_m2;
    } *msg = (message*)buffer;
    // only save, if there is a change, to save EEPROM
    if (config->offset_m1 != msg->offset_m1 || config->offset_m2 != msg->offset_m2) {
        config->offset_m1 = msg->offset_m1;
        config->offset_m2 = msg->offset_m2;
        saveConfig(*config);
        home();
    }
}

void Clock::sendConfig() {
    struct message {
        uint16_t offset_m1;
        uint16_t offset_m2;
    } *msg = (message*)buffer;
    msg->offset_m1 = config->offset_m1;
    msg->offset_m2 = config->offset_m2;
    buflen = sizeof(message);
    state = ANSWER;
}

void Clock::sendState() {
    struct message {
        int16_t s1;
        int16_t v1;
        int16_t s2;
        int16_t v2;
        uint8_t state1;
        uint8_t state2;
    } *msg = (message*)buffer;
    
    msg->s1 = m1->getPosition();
    msg->s2 = m2->getPosition();
    msg->v1 = m1->getSpeed();
    msg->v2 = m2->getSpeed();
    msg->state1 = m1->getState();
    msg->state2 = m2->getState();
    buflen = sizeof(message);
    /*Serial.println("Buffer filled with state");
    Serial.print(msg->s1);
    Serial.print(' ');
    Serial.print(msg->v1);
    Serial.print(" , ");
    Serial.print(msg->s2);
    Serial.print(' ');
    Serial.println(msg->v2); */
    state = ANSWER;
}