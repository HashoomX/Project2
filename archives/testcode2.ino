#include <Servo.h>

Servo esc;
Servo steer;

int potpin = 28;
int val;
#define trigPin 3
#define echoPin 4

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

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
  long duration, distance;

  // Ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration *0.034/2;
//  Serial.print("Distance: ");
//   Serial.print(distance);
  

  // Obstacle avoidance logic
  if (distance <= 200) { 
    // Obstacle detected, stop the vehicle
    esc.write(0);
    steer.write(0);
    Serial.println("Stopping.");
  } else {
    // No obstacle, continue normal operation
    val = analogRead(potpin);
    val = map(val, 0, 1023, 0, 180);
    esc.write(val);
    steer.write(val);
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(100); // Adjust the delay as needed
}

