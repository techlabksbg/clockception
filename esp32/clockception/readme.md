# Hardware
## Pullups
Pullups: https://www.ti.com/lit/an/slva689/slva689.pdf?ts=1781777657694&ref_url=https%253A%252F%252Fwww.google.com%252F
1k should be good enough, power is not a problem. Higher might be ok with lower frequency.
Better higher, like 2k or more (according to the human i2c-doctor).
## IO-Pins
### ESP32
https://docs.espressif.com/projects/arduino-esp32/en/latest/api/i2c.html

  * ESP32: SDA:21, SCL: 22
### Arduino Nano
  * Arduino SDA: A4, SCL: A5



# Protokoll
## General
https://en.wikipedia.org/wiki/I2C

Standard mode (Sm)	100 kbit/s

There exists a 10bit Address extension: https://www.ti.com/content/dam/videos/external-videos/de-de/8/3816841626001/6241024036001.mp4/subassets/adcs-introduction-to-i2c-reserved-addresses-presentation.pdf
Adresses starting with 111 10XX: 0x78-0x7b followed by second byte -> 10bits

Free addresses: 0x08 up to 0x77 -> 112 devices.

Hardware receivebuffer on Arduino: 32 Bytes. Longer Messages mess un I2C for several minutes.


## Broadcast (requires Arduino to be the receiver)
https://www.gammon.com.au/forum/?id=10896
'''
void setup () {
  Wire.begin (MY_ADDRESS);  // initialize hardware registers etc.

  TWAR = (MY_ADDRESS << 1) | 1;  // enable broadcasts to be received

  Wire.onReceive(receiveEvent);  // set up receive handler
  pinMode(LED, OUTPUT);          // for debugging, allow LED to be flashed
}  // end of setup
'''

https://ww1.microchip.com/downloads/en/AppNotes/atmel-2565-using-the-twi-module-as-protocol.i2c-slave_applicationnote_avr311.pdf



Rationale: https://github.com/Seeed-Studio/Arduino_IDE_for_RePhone/blob/master/hardware/arduino/avr/libraries/Wire/utility/twi.c#L99
'''
void twi_setAddress(uint8_t address)
{
  // set twi slave address (skip over TWGCE bit)
  TWAR = address << 1;
}
'''



# Clockception Protol (cubic version)


  * **Position**: 16-bit signed: unit steps, from -32'000 - 32'000 (16 revolutions)
  * **Velocity**: 16-bit signed: unit steps/s * 100  -> Maxspeed would be 33'333, so 32'000
  * **Time**: 16-bit unsigned: unit 0.01 s  -> Maxtime is about 65s

|Name | Address | Command | Params | Description |
| --- | ------- | ------- | ------ | ----------- |
| Home |   both     |    0    |  None  |  Reset (Home) |
| M1/M2 Animation | both | 1 and 2 | #Anim * 6 Bytes | Sends Animation for M1/M2 |
| Start | broadcast | 3 | None | Start Animation |
| Query Pos | individual | 4 | None | Request state, s1,v2 and s2, v2 and state1, state2 (10 Bytes) |
| Query Config | individual | 5 | None | Request config, offset1, offset2 (4 Bytes) |
| Set Config | individual | 6 | 2*int16_t | Request config, offset1, offset2 (4 Bytes) |




# Clockception Protocol (obsolete)
Broadcast Adress: 0, Other Adresses: 0x8 - 0x77

Position: Either 8 bit or 12.
Speed: Either 8 or 12 bits (max Speed 512)

Less commands, more params (like shortest path, orientation, absolute)


| Address | Command | Params | Description |
| ------- | ------- | ------ | ----------- |
|   both     |    0    |  None  |  Reset (Home) |
|   both    |    1    | p1, p2 | 2 1-Byte absolute positions for hands, effect immediately |
|   both    |    2    | p1, p2 | 2 12-bit absolute positions for hands  `p1 \| (p2 << 12)`  effect immediately |
|   both     |    3    | v1, v2 | 2 1-Byte speeds for hands effect immediately | 
|   both    |    4    | v1, v2 | 2 12-bit speeds for hands effect immediately | 
| individual |  5     | None | Request 1-byte positions (total 2 bytes).
| individual |  6     | None | Request positions and speeds as 12-bit values. (total of 6 bytes) Speeds will be 0xfff, if not initialized. | 
| both | 7 | p1, p2 | 2 16-bit signed absolute positions
| both | 8 | None | Start |
| both   | 9-12 |  see above | 2 1-Byte positions for hands, effect only after start |