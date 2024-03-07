/*
TRAXXAS PICO/MBED BRIDGE SERVO TEST

Control motor and steering using onboard variable resistor.
At startup, servos are set to mid point for 5 seconds (LED3 is on during)

JW CSEE 01/09/23
*/

// #include <Servo.h>
#include <Arduino.h>
#include <HCSR04.h>

void setup()
{
    Serial.begin(9600);
    Serial1.begin(9600);
}
void loop()
{
    //Serial1.println("A");
    Serial.println("Hello world");
    delay(1000);
}
