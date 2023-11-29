# Challenge 1 - Driving the car

In this challenge we all observed and took part in downloading the code from Moodle under challenge 1 Week 4.
Observation:
This Arduino code is designed for a Traxxas RC car with a Pico microcontroller and an mbed bridge. It uses the Servo library to control the electronic speed controller (ESC) and steering servo of the RC car. The setup function initializes the pins, attaches the servo objects to the corresponding pins, sets the initial positions of the servos to a mid-point, and then waits for 5 seconds with an LED on. After that, the loop continuously reads the analog value from a potentiometer connected to pin 28, maps the value to a servo angle range (0 to 180), and updates both the ESC and steering servo positions based on this value. There is a delay of 15 milliseconds between each servo update. The purpose is to control the motor and steering of the RC car using the variable resistor (potentiometer).

![code](https://cseegit.essex.ac.uk/23-24-ce201-col/23-24_CE201-col_team-19/-/blob/master/Rakshitha%20/Sprint%202:%20Week%204/Rakshitha_TraxxasMbedPico_steering_the_car_code.png)

`code` /*
TRAXXAS PICO/MBED BRIDGE SERVO TEST

Control motor and steering using onboard variable resistor.
At startup, servos are set to mid point for 5 seconds (LED3 is on during)

JW CSEE 01/09/23
*/

#include <Servo.h>

Servo esc;
Servo steer;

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
}

void loop() {
  
  val = analogRead(potpin);
  val = map(val, 0, 1023, 0, 180);
  esc.write(val);
  steer.write(val);
  delay(15); 
}

## explaination of code
- Libraries Used:
The code includes the Servo library for controlling servo motors.
Servo Objects:
Two Servo objects are declared: esc for controlling the electronic speed controller (ESC) and steer for controlling the steering servo.
- Analog Input:
An analog pin (pin 28) is defined for reading input from a potentiometer, and a variable val is declared to store the analog reading.
- Setup Function:
The setup function:
Sets pin 26 as an output and sets its digital state to HIGH.
Attaches the esc and steer servos to their respective pins (22 and 21).
Sets the initial position of both servos to 90 degrees.
Delays for 5 seconds (5000 milliseconds) with both servos at the mid-point.
Sets pin 26 to LOW.
- Loop Function:
The loop function continuously:
Reads the analog value from the potentiometer.
Maps the analog value from the range 0 to 1023 to the range 0 to 180.
Sets the position of both the esc and steer servos based on the mapped value.
Introduces a small delay of 15 milliseconds between servo updates.
- Functionality:
The code allows the user to control the motor (ESC) and steering of a remote-controlled vehicle using an onboard potentiometer.
During startup, both servos are set to the mid-point for 5 seconds, indicated by an LED on pin 26.

