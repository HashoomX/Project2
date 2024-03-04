/*
TRAXXAS PICO/MBED BRIDGE SERVO TEST

Control motor and steering using onboard variable resistor.
At startup, servos are set to mid point for 5 seconds (LED3 is on during)

JW CSEE 01/09/23
*/

#include <Servo.h>
#include <Arduino.h>
#include <HCSR04.h>

byte triggerPinLeft = 15;
byte echoPinLeft = 14;


byte triggerPinFront = 13;
byte echoPinFront = 12;


byte triggerPinRight = 1;
byte echoPinRight = 0;


constexpr int max_steer_value = 780;
constexpr int min_steer_value = 180;
constexpr int straight_steer_value = 480;


Servo esc;
Servo steer;


bool flag;

UltraSonicDistanceSensor distanceSensorLeft(triggerPinLeft, echoPinLeft);
UltraSonicDistanceSensor distanceSensorFront(triggerPinFront, echoPinFront);
UltraSonicDistanceSensor distanceSensorRight(triggerPinRight, echoPinRight);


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
  pinMode(triggerPinLeft, OUTPUT);
  pinMode (echoPinLeft, INPUT);
  pinMode(triggerPinFront, OUTPUT);
  pinMode (echoPinFront, INPUT);
  pinMode(triggerPinRight, OUTPUT);
  pinMode (echoPinRight, INPUT);
}


long convert_to_servo_val(int val) {
  return map(val, 0, 1023, 0, 180);
}


inline void turnRight()
{
  esc.write(180);
  steer.write(convert_to_servo_val(max_steer_value));
  delay(25);
}

inline void turnStraight()
{
  esc.write(180);
  steer.write(convert_to_servo_val(straight_steer_value));
  delay(25);
}

inline void turnBack()
{
  esc.write(0);
  steer.write(convert_to_servo_val(straight_steer_value));
  delay(25);
}

inline void turnLeft()
{
  esc.write(180);
  steer.write(convert_to_servo_val(min_steer_value));
  delay(25);
}

void loop() {
  // for(int i = 180; i <= 780; i += 40) {
  //   val =  map(i, 0, 1023, 0, 180);
  //   steer.write(val); 
  //   Serial.print("i: "); Serial.print(i); Serial.print("val: "); Serial.println(val);
  //   delay(100);
  // }

  int maxDistance = 20;

  while(true)
  {
    int distanceLeft = distanceSensorLeft.measureDistanceCm();
    Serial.println("Distance Left = " +String(distanceLeft));

    int distanceFront = distanceSensorFront.measureDistanceCm();
    Serial.println("Distance Front = " +String(distanceFront));

    int distanceRight = distanceSensorRight.measureDistanceCm();
    Serial.println("Distance Right = " +String(distanceRight));

    if(distanceFront < 10 || distanceLeft < 10 || distanceRight < 10 || (distanceFront < 10 && distanceLeft < 10 && distanceRight < 10))
    {
      if(distanceFront > 10 && distanceLeft > 10 && distanceRight > 10)
      {
        turnStraight();
        continue;
      }
      if(distanceFront > 10 && distanceLeft > 10 && distanceRight < 10)
      {
        turnLeft();
        continue;
      }
      if(distanceFront > 10 && distanceLeft < 10 && distanceRight > 10)
      {
        turnRight();
        continue;
      }
      if(distanceFront > 10 && distanceLeft < 10 && distanceRight < 10)
      {
        turnStraight();
        continue;
      }


      
      if(distanceFront < 10 && distanceLeft > 10 && distanceRight < 10)
      {
        turnLeft();
        continue;
      }
      if(distanceFront < 10 && distanceLeft < 10 && distanceRight > 10)
      {
        turnRight();
        continue;
      }
      if(distanceFront < 10 && distanceLeft > 10 && distanceRight > 10)
      {
        Serial.println("moving back");
        turnBack();
        continue;
      }
      if(distanceFront < 10 && distanceLeft < 10 && distanceRight < 10)
      {
        turnBack();
        continue;
      }
      else
      {
        turnStraight();
        continue;
      }
    }
    else 
    {
      Serial.println("Turn Straight 2");
      turnStraight();
    }
  }
}
