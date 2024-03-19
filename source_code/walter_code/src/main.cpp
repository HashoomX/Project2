#include <Servo.h>
#include <Arduino.h>
#include <HCSR04.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <Adafruit_MLX90614.h>

byte triggerPinLeft = 15;
byte echoPinLeft = 14;
byte triggerPinFront = 13;
byte echoPinFront = 12;
byte triggerPinRight = 17;
byte echoPinRight = 16;
byte triggerPinBack = 11;
byte echoPinBack = 10;
byte triggerPinBackRight = 9;
byte echoPinBackRight = 8;
byte triggerPinBackLeft = 7;
byte echoPinBackLeft = 6;

Servo esc;
Servo steer;

constexpr int max_steer_value = 780;
constexpr int min_steer_value = 180;
constexpr int straight_steer_value = 480;
int thershold = 25;
int potpin = 28;
int val;
bool flagFront, flagLeft, flagRight, flagBack, flagBackRight, flagBackLeft;

UltraSonicDistanceSensor distanceSensorLeft(triggerPinLeft, echoPinLeft);
UltraSonicDistanceSensor distanceSensorFront(triggerPinFront, echoPinFront);
UltraSonicDistanceSensor distanceSensorRight(triggerPinRight, echoPinRight);
UltraSonicDistanceSensor distanceSensorBack(triggerPinBack, echoPinBack);
UltraSonicDistanceSensor distanceSensorBackRight(triggerPinBackRight, echoPinBackRight);
UltraSonicDistanceSensor distanceSensorBackLeft(triggerPinBackLeft, echoPinBackLeft);

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 32

#define OLED_RESET     -1 
#define SCREEN_ADDRESS 0x3C

#define NUMFLAKES     10 

#define LOGO_HEIGHT   16
#define LOGO_WIDTH    16
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_MLX90614 mlx = Adafruit_MLX90614();

static const unsigned char PROGMEM logo_bmp[] =
{ 0b00000000, 0b11000000,
  0b00000001, 0b11000000,
  0b00000001, 0b11000000,
  0b00000011, 0b11100000,
  0b11110011, 0b11100000,
  0b11111110, 0b11111000,
  0b01111110, 0b11111111,
  0b00110011, 0b10011111,
  0b00011111, 0b11111100,
  0b00001101, 0b01110000,
  0b00011011, 0b10100000,
  0b00111111, 0b11100000,
  0b00111111, 0b11110000,
  0b01111100, 0b11110000,
  0b01110000, 0b01110000,
  0b00000000, 0b00110000 };

void testanimate(const uint8_t *bitmap, uint8_t w, uint8_t h);

void setup() 
{
  pinMode(26, OUTPUT);
  digitalWrite(26, HIGH);
  esc.attach(22);
  steer.attach(21);
  esc.write(90);
  steer.write(90);
  delay(20000);
  digitalWrite(26, LOW);
  
  //ultrasonic sensors pinmode for tigger and echo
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

  //UART Communication
  Serial.begin(9600);
  Serial1.begin(9600);

  mlx.begin();
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }

  // Show initial display buffer contents on the screen --
  // the library initializes this with an Adafruit splash screen.
  display.display();
  delay(2000); // Pause for 2 seconds

  // Clear the buffer
  display.clearDisplay();
  Serial.println("Adafruit MLX90614 test");    
}

//function to convert steer value
long convert_to_servo_val(int val) 
{
  return map(val, 0, 1023, 0, 180);
}

//fucntions to change direction of turn
inline void moveFoward()
{
  esc.write(180);
  steer.write(convert_to_servo_val(straight_steer_value));
}
inline void turnRight()
{
  esc.write(180);
  steer.write(convert_to_servo_val(max_steer_value));
}
inline void turnLeft()
{
  esc.write(180);
  steer.write(convert_to_servo_val(min_steer_value));
}
inline void reverse()
{
  esc.write(0);
  steer.write(convert_to_servo_val(straight_steer_value));
}
inline void reverseRight()
{
  esc.write(0);
  steer.write(convert_to_servo_val(min_steer_value));
}
inline void reverseLeft()
{
  esc.write(0);
  steer.write(convert_to_servo_val(max_steer_value));
}
inline void stopMove()
{
  esc.write(90);
  steer.write(convert_to_servo_val(straight_steer_value));
}


void loop() {
  //distance measurement initialisation
  int sumFront = 0;
  int avgFront = 0;
  int distanceFront = 0;
  //right
  int sumRight = 0;
  int avgRight = 0;
  int distanceRight = 0;
  //left
  int sumLeft = 0;
  int avgLeft = 0;
  int distanceLeft = 0;
  //back
  int sumBack = 0;
  int avgBack = 0;
  int distanceBack = 0;
  //back right
  int sumBackRight = 0;
  int avgBackRight = 0;
  int distanceBackRight = 0;
  //back left
  int sumBackLeft = 0;
  int avgBackLeft = 0;
  int distanceBackLeft = 0;
  
  while(true)
  {
    if(Serial1.available()) 
      {
        String str = Serial1.readStringUntil('\n');
        Serial.println(str);
        if(str.indexOf("same") >= 0)
          {
            Serial.println("[debug] STOP");
            stopMove();
            str = "";
            continue;
          }

      }

    display.clearDisplay();
    // Serial.print("Ambient = "); Serial.print(mlx.readAmbientTempC());
    Serial.print("*C\tObject = "); Serial.print(mlx.readObjectTempC()); Serial.println("*C");
    // Serial.print("Ambient = "); Serial.print(mlx.readAmbientTempF()); 
    // Serial.print("*F\tObject = "); Serial.print(mlx.readObjectTempF()); Serial.println("*F");
    //Serial.println();
    display.setTextSize(1);      // Normal 1:1 pixel scale
    display.setTextColor(SSD1306_WHITE); // Draw white te(xt
    display.setCursor(5, 0);     // Start at top-left corner
    display.println("Object = \n");
    display.println(mlx.readObjectTempC());
    display.display();
    //front avg distance 
    for(int i = 0; i < 5; i++)
    {
      distanceFront = distanceSensorFront.measureDistanceCm();
      sumFront = sumFront + distanceFront;
    }
    avgFront = sumFront/5;
    sumFront = 0;
    //front right avg distance
    for(int i = 0; i < 5; i++)
    {
      distanceRight = distanceSensorRight.measureDistanceCm();
      sumRight = sumRight + distanceRight;
    }
    avgRight = sumRight/5;
    sumRight = 0;
    //front left avg distance
    for(int i = 0; i < 5; i++)
    {
      distanceLeft = distanceSensorLeft.measureDistanceCm();
      sumLeft = sumLeft + distanceLeft;
    }
    avgLeft = sumLeft/5;
    sumLeft = 0;
    //back avg distance
    for(int i = 0; i < 5; i++)
    {
      distanceBack = distanceSensorBack.measureDistanceCm();
      sumBack = sumBack + distanceBack;
    }
    avgBack = sumBack/5;
    sumBack = 0;
    //back right avg distance
    for(int i = 0; i < 5; i++)
    {
      distanceBackRight = distanceSensorBackRight.measureDistanceCm();
      sumBackRight = sumBackRight + distanceBackRight;
    }
    avgBackRight = sumBackRight/5;
    sumBackRight = 0;
    //back left avg distance
    for(int i = 0; i < 5; i++)
    {
      distanceBackLeft = distanceSensorBackLeft.measureDistanceCm();
      sumBackLeft = sumBackLeft + distanceBackLeft;
    }
    avgBackLeft = sumBackLeft/5;
    sumBackLeft = 0;

    //Flag determination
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

    // if(Serial1.available()) 
    //   {
    //     String str = Serial1.readStringUntil('\n');
    //     Serial.println(str);
    //     if(str.indexOf("same") >= 0)
    //       {
    //         Serial.println("[debug] STOP");
    //         stopMove();
    //         str = "";
    //         continue;
    //       }

    //   }

    //Check cases for HCSR04 sensors 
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
      //checks if the RFID card matches with the UID and stops the car respectively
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