/*
TRAXXAS PICO/MBED BRIDGE SERVO TEST

Control motor and steering using onboard variable resistor.
At startup, servos are set to mid point for 5 seconds (LED3 is on during)

JW CSEE 01/09/23
*/

#include <Servo.h>
#include <Arduino.h>
#include <HCSR04.h>

const byte triggerPin = 15;
const byte echoPin = 14;
float maxDistance = 10.00;


constexpr int max_steer_value = 780;
constexpr int min_steer_value = 180;
constexpr int straight_steer_value = 480;

Servo esc;
Servo steer;

UltraSonicDistanceSensor distanceSensor(triggerPin, echoPin);

int potpin = 28;
int val;

void setup() {
  pinMode(26, OUTPUT);
  digitalWrite(26, HIGH);
  esc.attach(22);
  steer.attach(21);
  esc.write(90);
  steer.write(90);
  delay(5000);
  digitalWrite(26, LOW);
  pinMode(triggerPin, OUTPUT);
  pinMode (echoPin, INPUT);

  //HCSR04.begin(triggerPin, echoPin);
}

long convert_to_servo_val(int val) {
  return map(val, 0, 1023, 0, 180);
}

void loop() {
  // for(int i = 180; i <= 780; i += 40) {
  //   val =  map(i, 0, 1023, 0, 180);
  //   steer.write(val); 
  //   Serial.print("i: "); Serial.print(i); Serial.print("val: "); Serial.println(val);
  //   delay(100);
  // }
  // esc.write(180);
  // steer.write(convert_to_servo_val(max_steer_value));
  // // Serial.println(val);
  // delay(25);

  //double* distances = HCSR04.measureDistanceCm();
  
  // Serial.print("1: ");
  // Serial.print(distances[0]);
  // Serial.println(" cm");
  
  // Serial.println("---");
  // delay(250);
   float distance = distanceSensor.measureDistanceCm();
    Serial.println("Distance 1 = " +String(distance));
    if(distance > maxDistance)
    {
      Serial.println("Distance 1 is safe");
      esc.write(180);
      steer.write(convert_to_servo_val(straight_steer_value));
      delay(100);
    }
    else
    {
      Serial.println("Distance 1 is too close");
      esc.write(90);
      steer.write(convert_to_servo_val(straight_steer_value));
      Serial.println("stopping");
      delay(100);
    }
}
