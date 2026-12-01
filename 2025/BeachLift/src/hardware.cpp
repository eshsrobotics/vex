#include "vex.h"
#include "hardware.h"

#include <algorithm>
#include <vector>
#include <cmath>
#include <cstdlib>

using std::max;
using std::min;
using std::fabs;

vex::brain Brain;

std::vector<vex::motor> driveMotors;



void createDriveMotors(std::vector<int> driveMotorPorts) {
    for (size_t i = 0; i < driveMotorPorts.size(); i++) {
        int port = driveMotorPorts[i];
        driveMotors.emplace_back(std::abs(port) - 1, port < 0);
    }
}

// Index 6 = Brain port 7. Change false to true to reverse the motor.
vex::motor intakeMotor(6, false);
vex::motor liftMotor(7, false);
vex::motor clawMotor(8, false);

void intake(double intakeSpeed) {
    if (intakeSpeed == 0) {
        intakeMotor.stop(vex::brakeType::hold);
    } else {
        // a negative speed spins the motor the other way
        intakeMotor.spin(vex::directionType::fwd, intakeSpeed, vex::velocityUnits::pct);
    }
}

void lift(double liftSpeed) {
    if (liftSpeed == 0) {
        liftMotor.stop(vex::brakeType::hold);
    } else {
        // a negative speed spins the motor the other way
        liftMotor.spin(vex::directionType::fwd, liftSpeed, vex::velocityUnits::pct);
    }
}

void arcadeDrive(double frontBackSpeed, double turnSpeed) {

    size_t numberOfMotors = driveMotors.size();

    double leftMotorSpeed = (frontBackSpeed + turnSpeed);
    double rightMotorSpeed = (frontBackSpeed - turnSpeed);
    leftMotorSpeed = max(-100.0, min(leftMotorSpeed, 100.0));
    rightMotorSpeed = max(-100.0, min(rightMotorSpeed, 100.0));

    // Drive or stop the motors on the left side.
    for (size_t i = 0; i < numberOfMotors/2; i++) {
        if(fabs(leftMotorSpeed) > DEADZONE) {
            driveMotors[i].spin(vex::directionType::fwd, leftMotorSpeed, vex::velocityUnits::pct);
        } else {
            driveMotors[i].stop(vex::brakeType::brake);
        }
    }

    // Drive or stop the motors on the right side.
    for (size_t i = numberOfMotors/2; i < numberOfMotors; i++) {


        if(fabs(rightMotorSpeed) > DEADZONE) {
            driveMotors[i].spin(vex::directionType::fwd, rightMotorSpeed, vex::velocityUnits::pct);
        } else {
            driveMotors[i].stop(vex::brakeType::brake);
        }
    }
}

void hardStop() {
    size_t numberOfMotors = driveMotors.size();

    // Stop the motors on the left side.
    for (size_t i = 0; i < numberOfMotors/2; i++) {
        driveMotors[i].stop(vex::brakeType::hold);
    }

    // Stop the motors on the right side.
    for (size_t i = numberOfMotors/2; i < numberOfMotors; i++) {
        driveMotors[i].stop(vex::brakeType::hold);
    }
}

void claw(double clawSpeed) {
    if (clawSpeed == 0) {
        clawMotor.stop(vex::brakeType::hold);
    } else {
        // a negative speed spins the motor the other way
        clawMotor.spin(vex::directionType::fwd, clawSpeed, vex::velocityUnits::pct);
    }
}