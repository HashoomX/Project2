# Challenge 2 - Serial Peripheral Interface (SPI)
![image](Rakshitha/Screenshot_2023-11-29_at_8.51.52_PM.png)

The team's goal in this assignment was to connect a Raspberry PI Pico board to the sonar sensor that was installed in the labs. The connections were done in accordance with the instructions on the supplied YouTube video, which demonstrated how to connect a USB cable to a bread board and get a sensor to function. Using the supplied pinout as a guide, we connected the sensor's GND to the PICO board and its VDD to the appropriate pin on the board. The CLK (clock) of the board was connected to the trigger on the sensor. The video said that the physical pins 16, 17, and 19 and 20 might be utilised; however, after investigating deeper and examining the pinout, we discovered that the pins indicated for connection should actually be used. 

The new and correct pins that were used are:
GND on board - pin 23
VDD - pin 36 (3V3 out)
Trig on sensor was connected to pin 10 on the board 
Echo was connected to pin 9 on the board.

![BreadBoard circuit!](https://cseegit.essex.ac.uk/23-24-ce201-col/23-24_CE201-col_team-19/-/blob/master/Rakshitha%20/Sprint%202:%20Week%205/Challenge2_week5.png?ref_type=heads)

![test](https://cseegit.essex.ac.uk/23-24-ce201-col/23-24_CE201-col_team-19/-/blob/master/Rakshitha%20/Sprint%202:%20Week%205/Screenshot_2023-11-29_at_8.51.52_PM.png)


These were the inital connections. The code below is the MBed code found through this [link](https://os.mbed.com/users/ejteb/code/HC_SR04_Ultrasonic_Library/)
`code`
#include "Arduino.h"
 
class Ultrasonic {
public:
    Ultrasonic(int trigPin, int echoPin, float updateSpeed, float timeout);
    Ultrasonic(int trigPin, int echoPin, float updateSpeed, float timeout, void (*onUpdate)(int));
 
    void startUpdates();
    void pauseUpdates();
    void attachOnUpdate(void (*method)(int));
    void changeUpdateSpeed(float updateSpeed);
    float getUpdateSpeed();
    int isUpdated();
    void checkDistance();
    int getCurrentDistance();
 
private:
    int _trig;
    int _echo;
    float _updateSpeed;
    float _timeout;
    unsigned long start;
    unsigned long end;
    int done;
    int _distance;
    void (*_onUpdateMethod)(int);
 
    void _startT();
    void _updateDist();
    void _startTrig();
};
Ultrasonic::Ultrasonic(int trigPin, int echoPin, float updateSpeed, float timeout)
    : _trig(trigPin), _echo(echoPin), _updateSpeed(updateSpeed), _timeout(timeout) {}
 
Ultrasonic::Ultrasonic(int trigPin, int echoPin, float updateSpeed, float timeout, void (*onUpdate)(int))
    : _trig(trigPin), _echo(echoPin), _updateSpeed(updateSpeed), _timeout(timeout), _onUpdateMethod(onUpdate) {
    _t.start();
}
 
void Ultrasonic::_startT() {
    if (_t.read() > 600) {
        _t.reset();
    }
    start = micros();
}
 
void Ultrasonic::_updateDist() {
    end = micros();
    done = 1;
    _distance = (end - start) / 6;
    _tout.detach();
    _tout.attach(this, &Ultrasonic::_startTrig, _updateSpeed);
}
 
void Ultrasonic::_startTrig(void) {
    _tout.detach();
    digitalWrite(_trig, HIGH);
    delayMicroseconds(10);
    done = 0;
    attachInterrupt(digitalPinToInterrupt(_echo), _startT, RISING);
    attachInterrupt(digitalPinToInterrupt(_echo), _updateDist, FALLING);
    _tout.attach(this, &Ultrasonic::_startTrig, _timeout);
    digitalWrite(_trig, LOW);
}
 
int Ultrasonic::getCurrentDistance(void) {
    return _distance;
}
 
void Ultrasonic::pauseUpdates(void) {
    _tout.detach();
    detachInterrupt(digitalPinToInterrupt(_echo));
}
 
void Ultrasonic::startUpdates(void) {
    _startTrig();
}
 
void Ultrasonic::attachOnUpdate(void (*method)(int)) {
    _onUpdateMethod = method;
}
 
void Ultrasonic::changeUpdateSpeed(float updateSpeed) {
    _updateSpeed = updateSpeed;
}
 
float Ultrasonic::getUpdateSpeed() {
    return _updateSpeed;
}
 
int Ultrasonic::isUpdated(void) {
    int d = done;
    done = 0;
    return d;
}
 
void Ultrasonic::checkDistance(void) {
    if (isUpdated()) {
        (*_onUpdateMethod)(_distance);
    }
}

But this code can be be uploaded only using an MBed Compiler and cannot be compiled on Arduino IDE.
Thus, the code was changed to support the compilation through Arduino and as suggested by the supervisor, we tried to directly try the converted code on the PICO board on the car, as it is much feasible and efficient.
The below is the changed and complied code.


`code`
#include "Arduino.h"

// Declare the updateDistance function
void updateDistance(int distance);

class Ultrasonic {
public:
    Ultrasonic(int trigPin, int echoPin, float updateSpeed, float timeout);
    Ultrasonic(int trigPin, int echoPin, float updateSpeed, float timeout, void (*onUpdate)(int));

    void startUpdates();
    void pauseUpdates();
    void attachOnUpdate(void (*method)(int));
    void changeUpdateSpeed(float updateSpeed);
    float getUpdateSpeed();
    int isUpdated();
    void checkDistance();
    int getCurrentDistance();  // Added this method

private:
    int _trig;
    int _echo;
    float _updateSpeed;
    float _timeout;
    unsigned long start;
    unsigned long end;
    int done;
    int _distance;
    void (*_onUpdateMethod)(int);

    static Ultrasonic* instance; // Static instance for the interrupt handlers

    void _startT();
    void _updateDist();
    static void _startTrigWrapper();
    static void _startTWrapper();
    static void _updateDistWrapper();
    void _startTrig();
};

Ultrasonic* Ultrasonic::instance = nullptr;

Ultrasonic::Ultrasonic(int trigPin, int echoPin, float updateSpeed, float timeout)
    : _trig(trigPin), _echo(echoPin), _updateSpeed(updateSpeed), _timeout(timeout) {}

Ultrasonic::Ultrasonic(int trigPin, int echoPin, float updateSpeed, float timeout, void (*onUpdate)(int))
    : _trig(trigPin), _echo(echoPin), _updateSpeed(updateSpeed), _timeout(timeout), _onUpdateMethod(onUpdate) {
    instance = this; // Set the static instance to this object
}

void Ultrasonic::_startT() {
    if (millis() - start > 600) {
        start = millis();
    }
}

void Ultrasonic::_updateDist() {
    end = micros();
    done = 1;
    _distance = (end - start) / 6;
}

void Ultrasonic::_startTWrapper() {
    if (instance) {
        instance->_startT();
    }
}

void Ultrasonic::_updateDistWrapper() {
    if (instance) {
        instance->_updateDist();
    }
}

void Ultrasonic::_startTrigWrapper() {
    if (instance) {
        instance->_startTrig();
    }
}

void Ultrasonic::_startTrig() {
    noInterrupts();
    digitalWrite(_trig, HIGH);
    delayMicroseconds(10);
    done = 0;
    attachInterrupt(digitalPinToInterrupt(_echo), _startTWrapper, RISING);
    attachInterrupt(digitalPinToInterrupt(_echo), _updateDistWrapper, FALLING);
    interrupts();
    digitalWrite(_trig, LOW);
}

void Ultrasonic::startUpdates() {
    _startTrig();
}

void Ultrasonic::pauseUpdates() {
    detachInterrupt(digitalPinToInterrupt(_echo));
}

void Ultrasonic::attachOnUpdate(void (*method)(int)) {
    _onUpdateMethod = method;
}

void Ultrasonic::changeUpdateSpeed(float updateSpeed) {
    _updateSpeed = updateSpeed;
}

float Ultrasonic::getUpdateSpeed() {
    return _updateSpeed;
}

int Ultrasonic::isUpdated() {
    int d = done;
    done = 0;
    return d;
}

void Ultrasonic::checkDistance() {
    if (isUpdated()) {
        (*_onUpdateMethod)(_distance);
    }
}

int Ultrasonic::getCurrentDistance() {
    return _distance;
}

// Define the ultrasonic sensor's trig and echo pins
const int trigPin = 2;
const int echoPin = 3;
const int ledPin = 13;  // Assuming you have an LED connected to pin 13

// Create an instance of the Ultrasonic class
Ultrasonic ultrasonicSensor(trigPin, echoPin, 100, 2000, updateDistance);

void setup() {
    Serial.begin(9600);  // Initialize serial communication for debugging
    pinMode(ledPin, OUTPUT);  // Set the LED pin as an output

    Serial.println("Ultrasonic Distance Measurement Example");
}

void loop() {
    ultrasonicSensor.checkDistance();  // Check for updated distance readings

    // Example: Print distance to Serial Monitor
    int distance = ultrasonicSensor.isUpdated() ? ultrasonicSensor.getCurrentDistance() : -1;
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Example: Turn on the LED if the distance is below a certain threshold
    if (distance != -1 && distance < 20) {
        digitalWrite(ledPin, HIGH);  // Turn on the LED
    } else {
        digitalWrite(ledPin, LOW);  // Turn off the LED
    }

    delay(500);  // Add a small delay to make the Serial Monitor output more readable
}

// Callback function to be called when the distance is updated
void updateDistance(int distance) {
    // You can add additional actions based on the distance update if needed
}

This code is error free and complies easilt, but as we ran out of time, we could not test it on the car by uploading the code.

