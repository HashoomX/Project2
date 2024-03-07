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

## 
We as a team want to implement this into restaurants and delivery servers as a way for business to cut cost on labour leading to reduce prices for food as well as maintain a quick level of service that can run 24 hours with only the need for charging which should be less time than a human needs for breaks. This can also be used to bring items from one side of the kitchen to the other side for a large kitchen saving time and reducing the needs to block pathways leading to a more productive work environment. The car will also be able to have the box at the back removed this leads to flexibility to the business. They can pick what size they want the box to fit there needs and customise it at any time meaning it can be used for both small and big business. This is also in proportion to the size of the car the box should not be too big to hinder the business. We also want the cars body to be customisable for a business this can be used to display the logo of the business or advertisement of other business. The car will be easy to use so that staff training will only take a couple of hours to get used to how to interact with the car. This will also include how to maintain the robot in case of minor issues that might be present this will range from software updates, how to change the speed of the car, how to change the boxes , how to clean the car in the event it gets dirty and what to do if the  device used to communicate with the car is unable to do so.
