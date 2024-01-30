#include <Servo.h>
#define trigPin 3
#define echoPin 4

Servo esc;    // Servo object for controlling the motor (presumably ESC - Electronic Speed Controller)
Servo steer;  // Servo object for controlling the steering servo
Servo Distance;

int potpin = 28;  // Pin connected to the potentiometer
int val;          // Variable to store the potentiometer value

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(26, OUTPUT);    // Set pin 26 as an output
  digitalWrite(26, HIGH); // Set pin 26 to HIGH (turn on LED or some indicator)
  
  esc.attach(22);         // Attach the ESC control signal to pin 22
  steer.attach(21);       // Attach the steering servo control signal to pin 21

  esc.write(90);          // Set the motor (ESC) to the mid-point position (90 degrees)
  steer.write(90);        // Set the steering servo to the mid-point position (90 degrees)

  delay(5000);            // Wait for 5 seconds (LED on pin 26 is kept on during this time)

  digitalWrite(26, LOW);  // Turn off the LED on pin 26
}

void loop() {
  long duration, distance;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = (duration / 2) / 29.1; // Divide by 29.1 or use 58.2 for centimeters

  if (distance >= 2 && distance <= 400) {
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  } else {
    Serial.println("Out of range");
  }

  delay(1000); // Adjust the delay as needed



  val = analogRead(potpin);          // Read the analog value from the 
  Distance = analogRead (distance)
  val = map(val, 0, 1023, 0, 180);   // Map the potentiometer value to a range of 0-180 degrees
  esc.write(Distance);                    // Set the motor (ESC) position based on the potentiometer value
  steer.write(val);                  // Set the steering servo position based on the potentiometer value
  delay(15);                         // Small delay for stability
}

