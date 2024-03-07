#include <Arduino.h>

void setup()
{
    Serial.begin(9600);
    Serial1.begin(9600);
}
void loop()
{
    if(Serial1.available()) {
      String str = Serial1.readStringUntil('\n');
      Serial.println(str);
    }
}

