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

// Create an instance of the Ultrasonic class
Ultrasonic ultrasonicSensor(trigPin, echoPin, 100, 2000, updateDistance);

void setup() {
    Serial.begin(9600);  // Initialize serial communication for debugging

    Serial.println("Ultrasonic Distance Measurement Example");
}

void loop() {
    ultrasonicSensor.checkDistance();  // Check for updated distance readings

    // Example: Print distance to Serial Monitor
    int distance = ultrasonicSensor.isUpdated() ? ultrasonicSensor.getCurrentDistance() : -1;
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    delay(500);  // Add a small delay to make the Serial Monitor output more readable
}

// Callback function to be called when the distance is updated
void updateDistance(int distance) {
    // You can add additional actions based on the distance update if needed
}
