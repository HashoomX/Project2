#include <Arduino.h>
#include <HCSR04.h>

// Initialising the trigger and echo pins for the sensors in the front
const byte triggerPinFront = 13;
const byte echoPinFront = 12;
const byte triggerPinFrontRight = 16;
const byte echoPinFrontRight = 17;
const byte triggerPinFrontLeft = 18;
const byte echoPinFrontLeft = 19;

// Initialising the trigger and echo pins for the sensors at the back
const byte triggerPinBack = 20;
const byte echoPinBack = 21;
const byte triggerPinBackRight = 15;
const byte echoPinBackRight = 14;
const byte triggerPinBackLeft = 11;
const byte echoPinBackLeft = 10;


//Object for the sensor at the front
UltraSonicDistanceSensor distanceSensorFront(triggerPinFront, echoPinFront);
UltraSonicDistanceSensor distanceSensorFrontRight(triggerPinFrontRight, echoPinFrontRight);
UltraSonicDistanceSensor distanceSensorFrontLeft(triggerPinFrontLeft, echoPinFrontLeft);

//Object for the sensors at the back
UltraSonicDistanceSensor distanceSensorBack(triggerPinBack, echoPinBack);
UltraSonicDistanceSensor distanceSensorBackRight(triggerPinBackRight, echoPinBackRight);
UltraSonicDistanceSensor distanceSensorBackLeft(triggerPinBackLeft, echoPinBackLeft);

void setup () {
    Serial.begin(9600);  // We initialize serial connection so that we could print values from sensor.
}

void loop () {
    // Every 500 miliseconds, do a measurement using the sensor and print the distance in centimeters.
    float distanceFront = distanceSensorFront.measureDistanceCm();
    Serial.println("Front Distance = " + String(distanceFront));

    float distanceFrontRight = distanceSensorFrontRight.measureDistanceCm();
    Serial.println("Front Right Distance = " + String(distanceFrontRight));

    float distanceFrontLeft = distanceSensorFrontLeft.measureDistanceCm();
    Serial.println("Front Left Distance = " + String(distanceFrontLeft));


    float distanceBack = distanceSensorBack.measureDistanceCm();
    Serial.println("Back Distance = " + String(distanceBack));

    float distanceBackRight = distanceSensorBackRight.measureDistanceCm();
    Serial.println("Back Right Distance = " + String(distanceBackRight));

    float distanceBackLeft = distanceSensorBackLeft.measureDistanceCm();
    Serial.println("Back Left Distance = " + String(distanceBackLeft));

    delay(500);
}