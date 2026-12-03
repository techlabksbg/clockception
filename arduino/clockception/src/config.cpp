#include "config.h"

void saveConfig(Config &config) {
    uint8_t *addr = (uint8_t *) &config;
    for (unsigned int i=0; i<sizeof(Config); i++) {
        EEPROM.write(i, addr[i]);
    }
}

void loadConfig(Config &config) {
    uint8_t *addr = (uint8_t *) &config;
    for (unsigned int i=0; i<sizeof(Config); i++) {
        addr[i] = EEPROM.read(i);
    }
    // In case of non-sensical data (like new EEPROM)
    if (config.address<8 || config.address>120) {
        config.address=8;
        config.offset_m1 = 0;
        config.offset_m2 = 0;
        saveConfig(config);
    }
}

void showConfig(Config &config) {
  Serial.println("Clockception Config");
  Serial.print("Adress:   ");
  Serial.println(config.address);
  Serial.print("Offset 1: ");
  Serial.println(config.offset_m1);
  Serial.print("Offset 2: ");
  Serial.println(config.offset_m2);
}

void showHelp() {
    Serial.println("h: show this help");
    Serial.println("s: show current config");
    Serial.println("a 123: set I2C address to 123 (decimal)");
    Serial.println("o1 42: set motor1 offset to 42 (decimal)");
    Serial.println("o2 67: set motor2 offset to 67 (decimal)");
    Serial.println("z: zero in");
    Serial.println("d: start demo");
}

int parseInt(char *buffer, int start, int buffer_length) {
    int res = 0;
    bool digits = false;
    bool neg = false;
    for (;start<buffer_length; start++) {
        if (buffer[start]>='0' && buffer[start]<='9') {
            digits = true;
            res *= 10;
            res += buffer[start]-'0';
        } else {
            if (digits) return neg ? -res : res;
            if (!digits && buffer[start]=='-') {
                neg = true;
                digits = true;
            }
        }
    }
    return neg ? -res : res;
}

UserChoice configLoop(Config &config) {
    static char buffer[20];
    static unsigned int nbytes = 0;
    static unsigned long lastChristmas = 0;
    static bool enabled = true;
    if (!enabled) return Normal;
    if (millis()>lastChristmas+30000L) {  // disable after 30 seconds
        Serial.println("configLoop disabled");
        enabled = false;
        return Normal;
    }
    if (Serial.available()) {
        lastChristmas = millis()+30000L; // Keep open for another 30+30 seconds.
        if (nbytes<sizeof(buffer)) {
            buffer[nbytes++] = Serial.read();
        }
        // Echo
        Serial.print(buffer[nbytes-1]);
        if (nbytes == sizeof(buffer)) {
            Serial.println("Input too long, clearing buffer.");
            nbytes = 0;
        }
        if (nbytes>0 && (buffer[nbytes-1]==10 || buffer[nbytes-1]==13)) { // some newline arrived
            delay(1);
            while (Serial.available()) {
                Serial.read();
                delay(1);
            }
            if (buffer[0]=='h') {
                showHelp();
            } else if (buffer[0]=='s') {
                showConfig(config);
            } else if (buffer[0]=='d') {
                nbytes = 0;
                return Demo; // Start Demo mode
            } else if (buffer[0]=='z') {
                nbytes = 0;
                return Zero; // Start Demo mode
            } else if (buffer[0]=='a') {
                int r = parseInt(buffer, 1, nbytes);
                if (r>=8 && r<=119) {
                    config.address = r;
                    Serial.print("\nAddress set to ");
                    Serial.println(config.address);
                    Serial.println("Reboot microcontroller to apply the change.");
                    saveConfig(config);
                } else {
                    Serial.print("Only addresses form 8 upto and including 119 are allowed.");
                }
            } else if (buffer[0]=='o' && (buffer[1]=='1' || buffer[1]=='2')) {
                int r = parseInt(buffer, 2, nbytes);
                r = ((r % 2048) + 2048) % 2048; // Constrain to 0-2047
                if (buffer[1]=='1') {
                    config.offset_m1 = r;
                } else {
                    config.offset_m2 = r;
                }
                Serial.print("Set offset of motor ");
                Serial.print(buffer[1]-'0');
                Serial.print(" to ");
                Serial.println(r);
                Serial.println("Reboot microcontroller to apply the change.");
                saveConfig(config);
            } else {
                Serial.println("Bad command.");
                for (unsigned int i=0; i<nbytes; i++) {
                    Serial.print('[');
                    Serial.print(i);
                    Serial.print(']');
                    Serial.print((int)buffer[i]);
                    Serial.print(" <-> ");
                    Serial.println(buffer[i]);
                }
                showHelp();
            }

            nbytes = 0;         
        }
    }
    return Normal;
}