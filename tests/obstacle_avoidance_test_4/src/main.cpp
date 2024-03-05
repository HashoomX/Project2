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

byte triggerPinBack = 11;
byte echoPinBack = 10;

constexpr int max_steer_value = 780;
constexpr int min_steer_value = 180;
constexpr int straight_steer_value = 480;


Servo esc;
Servo steer;


bool flag;

UltraSonicDistanceSensor distanceSensorLeft(triggerPinLeft, echoPinLeft);
UltraSonicDistanceSensor distanceSensorFront(triggerPinFront, echoPinFront);
UltraSonicDistanceSensor distanceSensorRight(triggerPinRight, echoPinRight);
UltraSonicDistanceSensor distanceSensorBack(triggerPinBack, echoPinBack);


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
  
  pinMode(triggerPinBack, OUTPUT);
  pinMode (echoPinBack, INPUT);
}


long convert_to_servo_val(int val) {
  return map(val, 0, 1023, 0, 180);
}


inline void turnRight()
{
  esc.write(180);
  steer.write(convert_to_servo_val(max_steer_value));
  // delay(10);
}

inline void turnStraight()
{
  esc.write(180);
  steer.write(convert_to_servo_val(straight_steer_value));
  // delay(10);
}

inline void turnBack()
{
  esc.write(0);
  steer.write(convert_to_servo_val(straight_steer_value));
  // delay(10);
}

inline void turnBackRight()
{
  esc.write(0);
  steer.write(convert_to_servo_val(min_steer_value));
  // delay(10);
}

inline void turnBackLeft()
{
  esc.write(0);
  steer.write(convert_to_servo_val(max_steer_value));
  // delay(10);
}

inline void turnLeft()
{
  esc.write(180);
  steer.write(convert_to_servo_val(min_steer_value));
  // delay(10);
}

inline void stopMove()
{
  esc.write(90);
  steer.write(convert_to_servo_val(straight_steer_value));
  // delay(10);
}

void loop() {
  // for(int i = 2580; i <= 780; i += 40) {
  //   val =  map(i, 0, 25023, 0, 2580);
  //   steer.write(val); 
  //   Serial.print("i: "); Serial.print(i); Serial.print("val: "); Serial.println(val);
  //   delay(2500);
  // }

  //int maxDistance = 20;
  int sumLeft = 0;
  int avgLeft = 0;
  int distanceLeft = 0;
  int sumRight = 0;
  int avgRight = 0;
  int distanceRight = 0;
  int sumFront = 0;
  int avgFront = 0;
  int distanceFront = 0;
  int sumBack = 0;
  int avgBack = 0;
  int distanceBack = 0;
  
  while(true)
  {
    
    for(int i = 0; i < 5; i++)
    {
      distanceLeft = distanceSensorLeft.measureDistanceCm();
      //Serial.println("Distance Left = " +String(distanceLeft));
      sumLeft = sumLeft + distanceLeft;
      // delay(25);
    }
    avgLeft = sumLeft/5;
    Serial.println("Distance Left = " +String(avgLeft));
    sumLeft = 0;

    
    for(int i = 0; i < 5; i++)
    {
      distanceRight = distanceSensorRight.measureDistanceCm();
      //Serial.println("Distance Right = " +String(distanceRight));
      sumRight = sumRight + distanceRight;
      //Serial.println("Sum Right = " + String(sumRight));
      // delay(25);
    }
    avgRight = sumRight/5;
    Serial.println("Avg Right = " +String(avgRight));
    sumRight = 0;

    for(int i = 0; i < 5; i++)
    {
      distanceFront = distanceSensorFront.measureDistanceCm();
      //Serial.println("Distance Front = " +String(distanceFront));
      sumFront = sumFront + distanceFront;
      // delay(25);
    }
    avgFront = sumFront/5;
    Serial.println("Distance Front = " +String(avgFront));
    sumFront = 0;

   
    for(int i = 0; i < 5; i++)
    {
      distanceBack = distanceSensorBack.measureDistanceCm();
      //Serial.println("Distance Back = " +String(distanceBack));
      sumBack = sumBack + distanceBack;
      // delay(25);
    }
    avgBack = sumBack/5;
    Serial.println("Distance Back = " +String(avgBack));
    sumBack = 0;



    if(avgFront < 25 || avgLeft < 25 || avgRight < 25|| avgBack < 25 || (avgFront < 25 && avgLeft < 25 && avgRight < 25 && avgBack < 25))
    {
      
      if(avgFront > 25 && avgLeft > 25 && avgRight > 25 && avgBack > 25)
      {
        turnStraight();
        continue;
      }
      
      if(avgFront > 25 && avgLeft > 25 && avgRight > 25 && avgBack < 25)
      {
        turnStraight();
        continue;
      }
      
      if(avgFront > 25 && avgLeft > 25 && avgRight < 25 && avgBack > 25)
      {
        turnLeft();
        continue;
      }
      
      if(avgFront > 25 && avgLeft > 25 && avgRight < 25 && avgBack < 25)
      {
        turnLeft();
        continue;
      }
      
      if(avgFront > 25 && avgLeft < 25 && avgRight > 25 && avgBack > 25)
      {
        turnRight();
        continue;
      }
      
      if(avgFront > 25 && avgLeft < 25 && avgRight > 25 && avgBack < 25)
      {
        turnRight();
        continue;
      }
      
      if(avgFront > 25 && avgLeft < 25 && avgRight < 25 && avgBack > 25)
      {
        turnStraight();
        continue;
      }
      
      if(avgFront > 25 && avgLeft < 25 && avgRight < 25 && avgBack < 25)
      {
        turnStraight();
        continue;
      }
      
      if(avgFront < 25 && avgLeft > 25 && avgRight > 25 && avgBack < 25)
      {
        turnRight();
        continue;
      }
      
      if(avgFront < 25 && avgLeft > 25 && avgRight < 25 && avgBack > 25)
      {
        turnLeft();
        continue;
      }
      
      if(avgFront < 25 && avgLeft > 25 && avgRight < 25 && avgBack < 250)
      {
        turnLeft();
        continue;
      }
      
      if(avgFront < 25 && avgLeft < 25 && avgRight > 25 && avgBack > 25)
      {
        turnRight();
        continue;
      }
      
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
      
      if(avgFront < 25 && avgLeft < 25 && avgRight < 25 && avgBack < 25)
      {
        stopMove();
        continue;
      }
      else
      {
        Serial.println("Turn Straight 1");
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
