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
 
 
