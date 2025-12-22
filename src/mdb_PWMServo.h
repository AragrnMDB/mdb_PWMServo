#ifndef mdb_PWMServo_h
#define mdb_PWMServo_h

#include "Arduino.h"                                                                 // Standard types and constants of the Arduino language

#include <Adafruit_PWMServoDriver.h>

class mdb_PWMServo {
   public:
      mdb_PWMServo(byte servoNumber, unsigned int minPW, unsigned int maxPW, float minPos, float maxPos);      // Constructor
      void    slew(Adafruit_PWMServoDriver pwm, float destination);                  // slew to a position
      void    startMove(float destination, int duration, int moveType);              // Start a move to a position in a period of time (moveType 0=Linear, 1=smooth(sinusoidal))
      void    startMove(float destination, int duration);                            // Start a move to a position in a period of time
	  int     continueMove (Adafruit_PWMServoDriver pwm);                            // Continue a move to a position, returns the destination of this move (degrees)
	  bool    moving();                                                              // True if moving, false if not.
	  int     eStop(Adafruit_PWMServoDriver pwm);                                    // Sets moving flag to false, returns the stopping position (degrees)
   private:
      unsigned int posToPulseWidth(float position);                                  // internal function to calculate pulse width for a position
	  float elapsedTimeToPosition(unsigned long elapsedTime);                        // internal function to calculate the position for an elapset time
	  float elapsedTimeToPositionSmooth(unsigned long elapsedTime);                  // internal function to calculate the position for an elapset time (sinusoidal)
	  byte _servoNumber;                                                             // The number of the server for this object
	  int _moveType;                                                                 // The move type for this move
      unsigned int _minPW;                                                           // The current minimum pulse width of this instance
      unsigned int _maxPW;                                                           // The current maximum pulse width of this instance
	  unsigned int _pw;                                                              // Calculated Pulse Width for a position
	  float _pos;                                                                    // Calculated position for an elapsed time
      float _minPos;                                                                 // The current minimum position of this instance
	  float _maxPos;                                                                 // The current maximum position of this instance
	  unsigned int _pWRange;                                                         // The Pulse Width range
	  float _posRange;                                                               // The Position range
	  boolean _moving;                                                               // true if moving
	  float _startingPosition;                                                       // Starting position of move (end of last move or slew)
	  unsigned long _startingTime;                                                   // Time the move call was made
	  unsigned long _currentTime;                                                    // The time now
	  unsigned long _elapsedTime;   			 									 // Difference between _currentTime and _startingTime
	  float _destination;                                                            // Destination of a move
	  unsigned long _duration;                                                       // Duration of a move
	  float _intDest;                                                                // Destination for this slice
	  float _pi = 3.1415926;                                                         // Circumference of a circle divided by its diameter
};

#endif