
#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth tsy alefa - ampiasao "Tools > Board" ESP32 ary "Tools > Partition Scheme" misy Bluetooth
#endif

BluetoothSerial SerialBT;

const int RELAY_PIN = 2;   // GPIO nifandraisana tamin'ny relay/LED (ovay araka ny filaharan-taova)
const bool RELAY_ACTIVE_HIGH = true; // ovay ho false raha "active LOW" ny relay-nao

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  setLight(false); // jiro maty amin'ny fanombohana

  SerialBT.begin("ESP32_Light"); // ity no anarana hita amin'ny paramaetatra Bluetooth an'ny finday
  Serial.println("Bluetooth vonona - miandry fifandraisana...");
}

void loop() {
  if (SerialBT.available()) {
    char command = SerialBT.read();

    if (command == '1') {
      setLight(true);
      Serial.println("Jiro: MIREHITRA");
    } else if (command == '0') {
      setLight(false);
      Serial.println("Jiro: MATY");
    }
  }
}

void setLight(bool on) {
  if (RELAY_ACTIVE_HIGH) {
    digitalWrite(RELAY_PIN, on ? HIGH : LOW);
  } else {
    digitalWrite(RELAY_PIN, on ? LOW : HIGH);
  }
}