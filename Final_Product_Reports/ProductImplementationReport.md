# Project implementation 

## HC-SR04 Sensors:
The project’s function simplified is to have a car that’s uses ultrasonic sensor to avoid obstacles while delivering food from point A to point B and return to point A or go to another point.

![HCSR04 sensor](./images/HCSR04_sensor.jpeg)

### Implementation: 
![Test cases blueprint](./images/Test%20Code.jpeg)

**Example code snippet:**

```cpp
if(avgFront < 25 && avgLeft < 25 && avgRight > 25 && avgBack < 25)
{
    turnRight();
    continue;
}

if(avgFront < 25 && avgLeft > 25 && avgRight >25 && avgBack > 25)
{
    turnBackRight();
    continue;
}

if(avgFront < 25 && avgLeft < 25 && avgRight < 25 && avgBack > 25)
{
    turnBackLeft();
    continue;
}
```

## RFID RC522 

![RFID RC522](./images/rfid_rc522.webp)

**Code snippet to match the UID**

```cpp
Serial.print(F("Card UID:"));
for (byte i = 0; i < mfrc522.uid.size; i++) 
{
    Serial.print(mfrc522.uid.uidByte[i]);
    if(mfrc522.uid.uidByte[i] == UID_check[i])
    {
        Serial.println("Same!");
    } 
    else 
    {
        Serial.println("Not Same!");
    }
} 
Serial.println();
```

## ESP32 Bluetooth

![ESP32 Devkit](./images/esp32_bluetooth_module.jpeg)

**Code snippet for initial bluetooth test for ESP32 Devkit**

```cpp
#include <Arduino.h>
#include <BluetoothSerial.h>

BluetoothSerial SerialBT;

void setup() 
{
    // put your setup code here, to run once:
    Serial.begin(115200);
    SerialBT.begin("ESP32test"); //Bluetooth device name
}

void loop() 
{
/   / put your main code here, to run repeatedly:
    if (SerialBT.available()) 
    {
    Serial.println(SerialBT.readString());
    }
}
```
**Code snippet for UART communication**

```cpp
#include <Arduino.h>

void setup()
{
    Serial.begin(9600);
    Serial1.begin(9600);
}
void loop()
{
    if(Serial1.available()) 
    {
      String str = Serial1.readStringUntil('\n');
      Serial.println(str);
    }
}
```
