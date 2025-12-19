#include "Arduino.h"
#include "mdb_PWMServo.h"
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

mdb_PWMServo::mdb_PWMServo(byte servoNumber, unsigned int minPW, unsigned int maxPW, float minPos, float maxPos) { // Constructor
	_servoNumber = servoNumber;                                                       // Save this instances servo number
	_minPW = minPW;                                                                   // Save this instances minPW
	_maxPW = maxPW;                                                                   // Save this instances maxPW
	_minPos = minPos;                                                                 // Save this instances minPos
	_maxPos = maxPos;                                                                 // Save this instances maxPos
	_pWRange = _maxPW - _minPW;                                                       // Calculate the Pulse Width range
	_posRange = _maxPos - _minPos;                                                    // Calculate the Position range
	_moving = false;                                                                  // Not initially moving
}

unsigned int mdb_PWMServo::posToPulseWidth(float position) {                          // Caldulate the Pulse Width for a Position
	_pw = (unsigned int)(((position-_minPos)/_posRange)*(float)_pWRange)+_minPW;
	return _pw;
}

float mdb_PWMServo::elapsedTimeToPosition(unsigned long elapsedTime) {                // Calculate the Position for an elapsed time 
	_pos = (((float)elapsedTime / (float)_duration) * (_destination - _startingPosition)) + _startingPosition;
	return _pos;
}

float mdb_PWMServo::elapsedTimeToPositionSmooth(unsigned long elapsedTime) {          // Calculate the Position for an elapsed time 
	_pos = (1.0 + cos((1.0 + (float)elapsedTime / (float)_duration) * _pi)) * (_destination - _startingPosition) / 2.0 + _startingPosition;
	return _pos;
}

void mdb_PWMServo::slew(Adafruit_PWMServoDriver pwm, float destination) {         // Slew to a position
	pwm.setPWM(_servoNumber, 0, posToPulseWidth(destination));                        // Set the pulse width for the destination
	_startingPosition = destination;                                                  // Save the destination as the next starting position
}

void mdb_PWMServo::startMove(float destination, int duration, int moveType) {     // Start a move to a position in a time period
	_startingTime = micros();                                                         // Record the starting time
	_destination = destination;                                                       // Save the destination
	_duration = (unsigned long)duration * 1000;                                       // Save the duration (microseconds)
	_moveType = moveType;                                                             // Type of move
	_moving = true;                                                                   // Set the moving flag to true
}

void mdb_PWMServo::startMove(float destination, int duration) {                   // Start a move to a position in a time period
	_startingTime = micros();                                                         // Record the starting time
	_destination = destination;                                                       // Save the destination
	_duration = (unsigned long)duration * 1000;                                       // Save the duration (microseconds)
	_moveType = 0;                                                                    // Type of move (linear)
	_moving = true;                                                                   // Set the moving flag to true
}

int  mdb_PWMServo::continueMove(Adafruit_PWMServoDriver pwm) {                    // Continue a move
	_currentTime = micros();                                                          // Get the current time
	if(_currentTime < _startingTime) _startingTime = 0;                               // If the clock has rolled over, reset the starting time
	_elapsedTime = _currentTime - _startingTime;                                      // Calculate the elapsed time
	if(_elapsedTime >= _duration) {                                                   // If we've met or exceeded our duration
	    _intDest = _destination;
		_moving = false;                                                              // Turn off the moving flag
		_startingPosition = _destination;                                             // Save the destination as the next starting position
	} else {                                                                          // Else if we still have time to go
		if(_moveType == 1) {                                                          // If this is a SMOOTH (Sinusoidal) move
			_intDest = elapsedTimeToPositionSmooth(_elapsedTime);                     // Calculate the next interim destination (based on elapsed time) (sinusoidal)
		} else {                                                                      // Otherwise this is a LINEAR move
			_intDest = elapsedTimeToPosition(_elapsedTime);                           // Calculate the next interim destination (based on elapsed time)
		}                                                                             // End of If this is a SMOOTH (Sinusoidal) move
		_pw = posToPulseWidth(_intDest);                                              // Calculate the pulse width for the imterim destination
		pwm.setPWM(_servoNumber, 0, _pw);                                             // Set the pulse width for the interim destination
	}                                                                                 // End of If we've met or exceeded our duration
	_pw = posToPulseWidth(_intDest);                                                  // Calculate the pulse width for the destination
	pwm.setPWM(_servoNumber, 0, _pw);                                                 // Set the pulse width for the destination
	return _intDest;
}

boolean mdb_PWMServo::moving() {                                                  // Returns true if this servo is moving
	return _moving;                                                                   // Returns false if not
}

int mdb_PWMServo::eStop(Adafruit_PWMServoDriver pwm) {
	if(_moving) {
		_destination = _intDest;
		_startingPosition = _destination;
		_moving = false;
	}
	return _startingPosition;
}