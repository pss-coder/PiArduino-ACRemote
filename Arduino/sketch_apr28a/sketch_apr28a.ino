#define RAW_BUFFER_LENGTH 750        // AC remotes need more space
#define RECORD_GAP_MICROS 12000      // Important for AC protocols

#include <IRremote.hpp>

#define IR_RECEIVE_PIN 3

void setup() {
  Serial.begin(115200);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  Serial.println("Ready...");
}

void loop() {
  if (IrReceiver.decode()) {

    if (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_WAS_OVERFLOW) {
      Serial.println("OVERFLOW! Increase RAW_BUFFER_LENGTH further.");
    } else {
      // Print as C array, ready to paste into send sketch
      IrReceiver.printIRResultAsCArray(&Serial);
    }

    IrReceiver.resume();
  }
}