# Challenge 1 - Driving the car

In this challenge we all observed and took part in downloading the code from Moodle under challenge 1 Week 4.
Observation:
This Arduino code is designed for a Traxxas RC car with a Pico microcontroller and an mbed bridge. It uses the Servo library to control the electronic speed controller (ESC) and steering servo of the RC car. The setup function initializes the pins, attaches the servo objects to the corresponding pins, sets the initial positions of the servos to a mid-point, and then waits for 5 seconds with an LED on. After that, the loop continuously reads the analog value from a potentiometer connected to pin 28, maps the value to a servo angle range (0 to 180), and updates both the ESC and steering servo positions based on this value. There is a delay of 15 milliseconds between each servo update. The purpose is to control the motor and steering of the RC car using the variable resistor (potentiometer).
