#define RAW_BUFFER_LENGTH 750
#define RECORD_GAP_MICROS 12000
#include <IRremote.hpp>

#define IR_SEND_PIN 3

// Mitsubishi timing (keep as reference only)
#define HDR_MARK   3400
#define HDR_SPACE  1750
#define BIT_MARK    450
#define ONE_SPACE  1300
#define ZERO_SPACE  420
#define RPT_MARK    440
#define RPT_SPACE 17100

#define POWER_OFF   0x00
#define POWER_ON    0x20

#define MODE_AUTO   0x20
#define MODE_COOL   0x18
#define MODE_DRY    0x10
#define MODE_HEAT   0x08

#define FAN_AUTO    0x80
#define FAN_1       0x01
#define FAN_2       0x02
#define FAN_3       0x03

uint8_t climate2(uint8_t mode) {
  if (mode == MODE_HEAT) return 0x00;
  if (mode == MODE_COOL) return 0x06;
  if (mode == MODE_DRY)  return 0x02;
  return 0x00;
}

void buildPacket(uint8_t* d,
                 uint8_t power,
                 uint8_t mode,
                 uint8_t temp,
                 uint8_t fan) {

  d[0] = 0x23;
  d[1] = 0xCB;
  d[2] = 0x26;
  d[3] = 0x01;
  d[4] = 0x00;

  d[5] = power;
  d[6] = mode;
  d[7] = constrain(temp, 16, 31) - 16;
  d[8] = climate2(mode);
  d[9] = fan | 0x68 ; // swing down

  for (int i = 10; i < 17; i++) d[i] = 0x00;

  uint8_t crc = 0;
  for (int i = 0; i < 17; i++) crc += d[i];
  d[17] = crc;
}


uint16_t raw[300];
int idx = 0;

void addBit(bool b) {
  raw[idx++] = BIT_MARK;
  raw[idx++] = b ? ONE_SPACE : ZERO_SPACE;
}

void sendFrame(uint8_t* d) {
  idx = 0;

  // header
  raw[idx++] = HDR_MARK;
  raw[idx++] = HDR_SPACE;

  // 18 bytes LSB first
  for (int i = 0; i < 18; i++) {
    for (int b = 0; b < 8; b++) {
      addBit(d[i] & (1 << b));
    }
  }

  // repeat structure
  raw[idx++] = RPT_MARK;
  raw[idx++] = RPT_SPACE;

  IrSender.sendRaw(raw, idx, 38);
}
void sendPowerOn() {
  uint8_t data[18];
  buildPacket(data, POWER_ON, MODE_COOL, 24, FAN_AUTO);
  sendFrame(data);
}

void sendPowerOff() {
  uint8_t data[18];
  buildPacket(data, POWER_OFF, MODE_COOL, 24, FAN_AUTO);
  sendFrame(data);
}

// ────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  IrSender.begin(IR_SEND_PIN);

  // ✏️ Edit these to your desired settings:
  // sendPowerOn(24, MODE_COOL, FAN_AUTO, VANE_V_AUTO, VANE_H_NOTSET);
  // sendPowerOff();
    //sendPowerOn();
     sendPowerOff();

  Serial.println("Done.");
}

void loop() {}