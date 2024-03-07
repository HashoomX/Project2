#include <Arduino.h>
#include <BluetoothSerial.h>

BluetoothSerial SerialBT;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  SerialBT.begin("ESP32test"); //Bluetooth device name
}

void loop() {
  // put your main code here, to run repeatedly:
  if (SerialBT.available()) {
    Serial.println(SerialBT.readString());
  }
}