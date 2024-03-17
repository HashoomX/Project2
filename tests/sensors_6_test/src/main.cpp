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

byte triggerPinBackRight = 9;
byte echoPinBackRight = 8;

byte triggerPinBackLeft = 7;
byte echoPinBackLeft = 6;

constexpr int max_steer_value = 780;
constexpr int min_steer_value = 180;
constexpr int straight_steer_value = 480;


Servo esc;
Servo steer;


bool flagFront, flagLeft, flagRight, flagBack, flagBackRight, flagBackLeft;
int thershold = 25;

UltraSonicDistanceSensor distanceSensorLeft(triggerPinLeft, echoPinLeft);
UltraSonicDistanceSensor distanceSensorFront(triggerPinFront, echoPinFront);
UltraSonicDistanceSensor distanceSensorRight(triggerPinRight, echoPinRight);
UltraSonicDistanceSensor distanceSensorBack(triggerPinBack, echoPinBack);
UltraSonicDistanceSensor distanceSensorBackRight(triggerPinBackRight, echoPinBackRight);
UltraSonicDistanceSensor distanceSensorBackLeft(triggerPinBackLeft, echoPinBackLeft);

int potpin = 28;
int val;

void setup() {
  pinMode(26, OUTPUT);
  digitalWrite(26, HIGH);
  esc.attach(22);
  steer.attach(21);
  esc.write(90);
  steer.write(90);
  delay(20000);
  digitalWrite(26, LOW);
  
  pinMode(triggerPinLeft, OUTPUT);
  pinMode (echoPinLeft, INPUT);

  pinMode(triggerPinFront, OUTPUT);
  pinMode (echoPinFront, INPUT);

  pinMode(triggerPinRight, OUTPUT);
  pinMode (echoPinRight, INPUT);
  
  pinMode(triggerPinBack, OUTPUT);
  pinMode (echoPinBack, INPUT);

  pinMode(triggerPinBackRight, OUTPUT);
  pinMode (echoPinBackRight, INPUT);

  pinMode(triggerPinBackLeft, OUTPUT);
  pinMode (echoPinBackLeft, INPUT);  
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

inline void moveFoward()
{
  esc.write(180);
  steer.write(convert_to_servo_val(straight_steer_value));
  // delay(10);
}

inline void reverse()
{
  esc.write(0);
  steer.write(convert_to_servo_val(straight_steer_value));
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

inline void reverseRight()
{
  esc.write(0);
  steer.write(convert_to_servo_val(min_steer_value));
  // delay(10);
}
inline void reverseLeft()
{
  esc.write(0);
  steer.write(convert_to_servo_val(max_steer_value));
  // delay(10);
}

void loop() {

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
  int sumBackRight = 0;
  int avgBackRight = 0;
  int distanceBackRight = 0;
  int sumBackLeft = 0;
  int avgBackLeft = 0;
  int distanceBackLeft = 0;
  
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

    for(int i = 0; i < 5; i++)
    {
      distanceBackRight = distanceSensorBackRight.measureDistanceCm();
      //Serial.println("Distance Left = " +String(distanceLeft));
      sumBackRight = sumBackRight + distanceBackRight;
      // delay(25);
    }
    avgBackRight = sumBackRight/5;
    Serial.println("Distance Back Right = " +String(avgBackRight));
    sumBackRight = 0;

    for(int i = 0; i < 5; i++)
    {
      distanceBackLeft = distanceSensorBackLeft.measureDistanceCm();
      //Serial.println("Distance Left = " +String(distanceLeft));
      sumBackLeft = sumBackLeft + distanceBackLeft;
      // delay(25);
    }
    avgBackLeft = sumBackLeft/5;
    Serial.println("Distance Back left = " +String(avgBackLeft));
    sumBackLeft = 0;

    //front
    if(avgFront < thershold)
    {
      flagFront = 1;
    }
    else 
    {
      flagFront = 0;
    }

    //right
    if(avgRight < thershold)
    {
      flagRight = 1;
    }
    else 
    {
      flagRight = 0;
    }

    //left
    if(avgLeft < thershold)
    {
      flagLeft = 1;
    }
    else
    {
      flagLeft = 0;
    }

    //back
    if(avgBack < thershold)
    {
      flagBack = 1;
    }
    else
    {
      flagBack = 0;
    }

    //back right
    if(avgBackRight < thershold)
    {
      flagBackRight = 1;
    }
    else
    {
      flagBackRight = 0;
    }

    //back left
    if(avgBackLeft < thershold)
    {
      flagBackLeft = 1;
    }
    else
    {
      flagBackLeft = 0;
    }


    if(flagFront == 1 || flagRight == 1 || flagLeft == 1 || flagBack == 1 || flagBackRight == 1 || flagBackLeft == 1 
      || (flagFront == 1 && flagRight == 1 && flagLeft == 1 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 1))
    {
      //0
      if(flagFront == 0 && flagRight == 0 && flagLeft == 0 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 0)
      {
        moveFoward();
        continue;
      }
      //2
      if(flagFront == 0 && flagRight == 0 && flagLeft == 0 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 1)
      {
        moveFoward();
        continue;
      }
      //2
      if(flagFront == 0 && flagRight == 0 && flagLeft == 0 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 0) 
      {
        moveFoward();
        continue;
      }
      //3
      if(flagFront == 0 && flagRight == 0 && flagLeft == 0 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 1)
      {
        moveFoward();
        continue;
      }
      //4
      if(flagFront == 0 && flagRight == 0 && flagLeft == 0 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 0)
      {
        moveFoward();
        continue;
      }
      //5
      if(flagFront == 0 && flagRight == 0 && flagLeft == 0 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 1)
      {
        moveFoward();
        continue;
      }
      //6
      if(flagFront == 0 && flagRight == 0 && flagLeft == 0 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 0)
      {
        moveFoward();
        continue;
      }
      //7
      if(flagFront == 0 && flagRight == 0 && flagLeft == 0 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 1)
      {
        moveFoward();
        continue;
      }
      //8
      if(flagFront == 0 && flagRight == 0 && flagLeft == 1 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 0)
      {
        turnRight();
        continue;
      }
      //9
      if(flagFront == 0 && flagRight == 0 && flagLeft == 1 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 1)
      {
        turnRight();
        continue;
      }
      //10
      if(flagFront == 0 && flagRight == 0 && flagLeft == 1 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 0)
      {
        turnRight();
        continue;
      }
      //11
      if(flagFront == 0 && flagRight == 0 && flagLeft == 1 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 1)
      {
        turnRight();
        continue;
      }
      //12
      if(flagFront == 0 && flagRight == 0 && flagLeft == 1 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 0)
      {
        turnRight();
        continue;
      }
      //13 
      if(flagFront == 0 && flagRight == 0 && flagLeft == 1 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 1)
      {
        turnRight();
        continue;
      }
      //14 
      if(flagFront == 0 && flagRight == 0 && flagLeft == 1 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 0)
      {
        turnRight();
        continue;
      }
      //15
      if(flagFront == 0 && flagRight == 0 && flagLeft == 1 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 1)
      {
        turnRight();
        continue;
      }

      //16 
      if(flagFront == 0 && flagRight == 1 && flagLeft == 0 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 0)
      {
        turnLeft();
        continue;
      }
      //17
      if(flagFront == 0 && flagRight == 1 && flagLeft == 0 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 1)
      {
        turnLeft();
        continue;
      }
      //18
      if(flagFront == 0 && flagRight == 1 && flagLeft == 0 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 0)
      {
        turnLeft();
        continue;
      }
      //19
      if(flagFront == 0 && flagRight == 1 && flagLeft == 0 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 1)
      {
        turnLeft();
        continue;
      }
      //20
      if(flagFront == 0 && flagRight == 1 && flagLeft == 0 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 0)
      {
        turnLeft();
        continue;
      }
      //21
      if(flagFront == 0 && flagRight == 1 && flagLeft == 0 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 1)
      {
        turnLeft();
        continue;
      }
      //22
      if(flagFront == 0 && flagRight == 1 && flagLeft == 0 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 0)
      {
        turnLeft();
        continue;
      }
      //23
      if(flagFront == 0 && flagRight == 1 && flagLeft == 0 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 1)
      {
        turnLeft();
        continue;
      }
      
      //24: back 1
      if(flagFront == 0 && flagRight == 1 && flagLeft == 1 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 0)
      {
        reverse();
        delay(2000);
        reverseLeft();
        delay(2000);
        continue;
      }
      //25: back 2
      if(flagFront == 0 && flagRight == 1 && flagLeft == 1 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        reverseRight();
        delay(2000);
        continue;
      }
      //26: back 3 
      if(flagFront == 0 && flagRight == 1 && flagLeft == 1 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 0)
      {
        reverse();
        delay(2000);
        reverseLeft();
        delay(2000);
        continue;
      }
      //27: back 4
      if(flagFront == 0 && flagRight == 1 && flagLeft == 1 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        turnRight();
        delay(2000);
        continue;
      }
      //28: back 5
      if(flagFront == 0 && flagRight == 1 && flagLeft == 1 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 0)
      {
        reverseRight();
        delay(2000);
        continue;
      }
      //29: back 6
      if(flagFront == 0 && flagRight == 1 && flagLeft == 1 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 1)
      {
        reverseRight();
        delay(2000);
        continue;
      }
      //30: back 7
      if(flagFront == 0 && flagRight == 1 && flagLeft == 1 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 0)
      {
        reverseLeft();
        delay(2000);
        continue;
      }

      //31
      if(flagFront == 0 && flagRight == 1 && flagLeft == 1 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 1)
      {
        moveFoward();
        continue;
      }

      //32: back 8
      if(flagFront == 1 && flagRight == 0 && flagLeft == 0 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 0)
      {
        reverse();
        delay(2000);
        reverseRight();
        delay(2000);
        continue;
      }
      //33: back 9
      if(flagFront == 1 && flagRight == 0 && flagLeft == 0 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        reverseRight();
        delay(2000);
        continue;
      }
      //34: back 10
      if(flagFront == 1 && flagRight == 0 && flagLeft == 0 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 0)
      {
        reverse();
        delay(2000);
        reverseLeft();
        delay(2000);
        continue;
      }
      //35: back 11
      if(flagFront == 1 && flagRight == 0 && flagLeft == 0 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        turnRight();
        delay(2000);
        continue;
      }
      //36: back 12
      if(flagFront == 1 && flagRight == 0 && flagLeft == 0 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 0)
      {
        reverseRight();
        delay(2000);
        continue;
      }
      //37: back 13
      if(flagFront == 1 && flagRight == 0 && flagLeft == 0 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 1)
      {
        reverseRight();
        delay(2000);
        continue;
      }
      //38: back 14
      if(flagFront == 1 && flagRight == 0 && flagLeft == 0 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 0)
      {
        reverseLeft();
        delay(2000);
        continue;
      }
      //39: back 15
      if(flagFront == 1 && flagRight == 0 && flagLeft == 0 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        turnRight();
        continue;
      }
      //40: back 16
      if(flagFront == 1 && flagRight == 0 && flagLeft == 1 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 0)
      {
        reverse();
        delay(2000);
        reverseLeft();
        delay(2000);
        continue;
      }
      //41: back 17
      if(flagFront == 1 && flagRight == 0 && flagLeft == 1 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        reverseRight();
        delay(2000);
        continue;
      }
      //42: back 18
      if(flagFront == 1 && flagRight == 0 && flagLeft == 1 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 0)
      {
        reverse();
        delay(2000);
        reverseLeft();
        delay(2000);
        continue;
      }
      //43: back 19
      if(flagFront == 1 && flagRight == 0 && flagLeft == 1 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        turnRight();
        continue;
      }
      //44: back 20
      if(flagFront == 1 && flagRight == 0 && flagLeft == 1 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 0)
      {
        reverseRight();
        delay(2000);
        turnRight();
        continue;
      }
      //45: back 21 
      if(flagFront == 1 && flagRight == 0 && flagLeft == 1 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 1)
      {
        reverseRight();
        delay(2000);
        continue;
      }
      //46: back 22
      if(flagFront == 1 && flagRight == 0 && flagLeft == 1 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 0)
      {
        reverseLeft();
        delay(2000);
        continue;
      }
      //47: back 23
      if(flagFront == 1 && flagRight == 0 && flagLeft == 1 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        turnRight();
        continue;
      }
      //48: back 24
      if(flagFront == 1 && flagRight == 1 && flagLeft == 0 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 0)
      {
        reverse();
        delay(2000);
        reverseLeft();
        delay(2000);
        continue;
      }
      //49: back 25
      if(flagFront == 1 && flagRight == 1 && flagLeft == 0 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        reverseRight();
        delay(2000);
        continue;
      }
      //50: back 26
      if(flagFront == 1 && flagRight == 1 && flagLeft == 0 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 0)
      {
        reverse();
        delay(2000);
        reverseLeft();
        delay(2000);
        continue;
      }

      //51: back 27
      if(flagFront == 1 && flagRight == 1 && flagLeft == 0 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        turnLeft();
        continue;
      }
      //52: back 28
      if(flagFront == 1 && flagRight == 1 && flagLeft == 0 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 0)
      {
        reverseRight();
        delay(2000);
        turnLeft();
        continue;
      }
      //53: back 29
      if(flagFront == 1 && flagRight == 1 && flagLeft == 0 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 1)
      {
        reverseRight();
        delay(2000);
        turnLeft();
        continue;
      }
      //54: back 30
      if(flagFront == 1 && flagRight == 1 && flagLeft == 0 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 0)
      {
        reverseLeft();
        delay(2000);
        turnLeft();
        continue;
      }
      //55: back 31
      if(flagFront == 1 && flagRight == 1 && flagLeft == 0 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        turnLeft();
        continue;
      }
      //56: back 32
      if(flagFront == 1 && flagRight == 1 && flagLeft == 1 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 0)
      {
        reverse();
        delay(2000);
        reverseLeft();
        delay(2000);
        continue;
      }
      //57: back 33
      if(flagFront == 1 && flagRight == 1 && flagLeft == 1 && flagBack == 0 && flagBackRight == 0 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        reverseRight();
        delay(2000);
        continue;
      }
      //58: back 34
      if(flagFront == 1 && flagRight == 1 && flagLeft == 1 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 0)
      {
        reverse();
        delay(2000);
        reverseLeft();
        delay(2000);
        continue;
      }
      //59: back 35
      if(flagFront == 1 && flagRight == 1 && flagLeft == 1 && flagBack == 0 && flagBackRight == 1 && flagBackLeft == 1)
      {
        reverse();
        delay(2000);
        turnRight();
        continue;
      }
      //60: back 36
      if(flagFront == 1 && flagRight == 1 && flagLeft == 1 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 0)
      {
        reverseRight();
        delay(2000);
        turnLeft();
        continue;
      }
      //61: back 37
      if(flagFront == 1 && flagRight == 1 && flagLeft == 1 && flagBack == 1 && flagBackRight == 0 && flagBackLeft == 1)
      {
        reverseRight();
        delay(2000);
        turnRight();
        continue;
      }
      //62: back 38
      if(flagFront == 1 && flagRight == 1 && flagLeft == 1 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 0)
      {
        reverseLeft();
        delay(2000);
        turnLeft();
        continue;
      }
      //63
      if(flagFront == 1 && flagRight == 1 && flagLeft == 1 && flagBack == 1 && flagBackRight == 1 && flagBackLeft == 1)
      {
        stopMove();
        continue;
      }
      else
      {
        moveFoward();
        continue;
      }
    }
    else
    {
      moveFoward();
      continue;
    }
  }
}