# mdb_PWMServo  


This is an Arduino library that controls servos through the Adafruit xxxxxxx board.  

To use the functions in the library include the file mdb_PWMServo.h.  

## Constructors

There is one constructor that you can use to instantiate your servo.
- mdb_PWMServo(byte servoNumber, unsigned int minPW, unsigned int maxPW, float minPos, float maxPos);      // Constructor  

## Functions

There are six public functions available for your servo.
- void    slew(Adafruit_PWMServoDriver pwm, float destination);                  // slew to a position
- void    startMove(float destination, int duration, int moveType);              // Start a move to a position in a period of time (moveType 0=Linear, 1=smooth(sinusoidal))
- void    startMove(float destination, int duration);                            // Start a move to a position in a period of time
- int     continueMove (Adafruit_PWMServoDriver pwm);                            // Continue a move to a position, returns the destination of this move (degrees)
- bool    moving();                                                              // True if moving, false if not.
- int     eStop(Adafruit_PWMServoDriver pwm);                                    // Sets moving flag to false, returns the stopping position (degrees)

## Sample code  

```` c++

````

## Note:

The mdb_PWMServo library uses (depends on) the mdb_timer library.

## Remote repository

The remote repository for this project is hosted on GitHub at the following address: https://github.com/AragrnMDB/mdb_PWMServo.   

