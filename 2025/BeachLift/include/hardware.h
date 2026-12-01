#ifndef HARDWARE_H
#define HARDWARE_H

#include "vex.h"
#include <vector>

extern vex::brain Brain;

extern std::vector<vex::motor> driveMotors;

void createDriveMotors(std::vector<int> driveMotorPorts);

void arcadeDrive(double frontBackSpeed, double turnSpeed);

void intake(double intakeSpeed);

void lift(double liftSpeed);

void hardStop();

void claw(double clawSpeed);
    
const double intakeSpeed = 100.0;   // percent, up to 100

const double liftSpeed = 100.0;   // percent, up to 100

const double DEADZONE = 5.0;

const double stop = 0.0;

const double clawSpeed = 100.0;   // percent, up to 100

#endif