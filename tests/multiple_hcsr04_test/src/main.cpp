#include <Arduino.h>
#include <HCSR04.h>

// Initialize sensor that uses digital pins 13 and 12.
const byte triggerPin = 13;
const byte echoPin = 12;
//un-comment the line below to test the code for 2 sensors
// const byte triggerPin2 = 16;
// const byte echoPin2 = 17;

UltraSonicDistanceSensor distanceSensor(triggerPin, echoPin);
// UltraSonicDistanceSensor distanceSensor2(triggerPin2, echoPin2);

void setup () {
    Serial.begin(9600);  // We initialize serial connection so that we could print values from sensor.
}

void loop () {
    // Every 500 miliseconds, do a measurement using the sensor and print the distance in centimeters.
    float distance = distanceSensor.measureDistanceCm();
    Serial.println("Distance 1 = " +String(distance));
    // float distance2 = distanceSensor2.measureDistanceCm();
    //  Serial.println("Distance 2 = " +String(distance2));
    delay(500);
}