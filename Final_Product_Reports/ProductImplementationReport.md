# Project implementation 

![Architecture Diagram](./images/Architecture%20diagram.png)

## HC-SR04 Sensors:
The project’s function simplified is to have a car that’s uses ultrasonic sensor to avoid obstacles while delivering food from point A to point B and return to point A or go to another point.

![HCSR04 sensor](./images/HCSR04_sensor.jpeg)

### Implementation: 
<img src="./images/Test%20Code.jpeg" alt="drawing" width="200"/><br>
<!-- ![Test cases blueprint](./images/Test%20Code.jpeg) -->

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
<img src="./images/rfid_rc522.webp" alt="drawing" width="200"/><br>
<!-- ![RFID RC522](./images/rfid_rc522.webp) -->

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

<img src="./images/esp32_bluetooth_module.jpeg" alt="drawing" width="200"/><br>
<!-- ![ESP32 Devkit](./images/esp32_bluetooth_module.jpeg) -->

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
## MIT App Inventor
<img src="./images/screen1_splash_screen_WTW_App.png" alt="drawing" width="400"/><br>
<!-- ![Walter App](./images/screen1_splash_screen_WTW_App.png) -->

We used MIT App inventor to implement an app with bluetooth functionality.

## Imported Libraries

### Pico
On the Pico board we used [Servo Library](https://github.com/arduino-libraries/Servo) to control the `esc` and the `steer` of the car. 

### HCSR04 
For the ultrasonic sensors, the library used is [HCSR04 Library](https://github.com/Martinsos/arduino-lib-hc-sr04.git), allowing the car to read the distance between the obstacle and the car. 

### ESP32

#### Bluetooth 
Bluetooth is used to communicate with the App. The library could not be linked as it is built-in library in Ardunio framework (Hardware Abstraction Layer)

#### RFID
The [MFRC522 Library](https://github.com/miguelbalboa/rfid.git) which is used to read and dump the UID and other meta data of the RFID card or fob. 

### MLX90614 
The [MLX90614 Temperature Sensor Library](https://github.com/stevemarple/MLX90614.git) is used to measure temperatures using I2C.

## Known Issues
- The speed of the motors cannot be controlled. This makes the obstacle avoidance less versatile. 
- The App doesn't discover nearby bluetooth peripherals.
- The temperature sensor is not integrated and tested.