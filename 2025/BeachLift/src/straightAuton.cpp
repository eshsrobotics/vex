#include "vex.h"
#include "hardware.h"
#include "straightAuton.h"



void StraightAuton::spinSides(double leftRotations, double rightRotations,
                              double speed, double timeoutMs) {
    size_t half = driveMotors.size() / 2;   

    for (size_t i = 0; i < driveMotors.size(); i++) {
        driveMotors[i].resetPosition();     
    }


    for (size_t i = 0; i < half; i++) {
        driveMotors[i].spinFor(leftRotations, vex::rotationUnits::rev,
                               speed, vex::velocityUnits::pct, false);
    }
    for (size_t i = half; i < driveMotors.size(); i++) {
        driveMotors[i].spinFor(rightRotations, vex::rotationUnits::rev,
                               speed, vex::velocityUnits::pct, false);
    }

    waitForDrive(timeoutMs);
}


void StraightAuton::waitForDrive(double timeoutMs) {
    vex::timer clock;
    while (clock.time(vex::timeUnits::msec) < timeoutMs) {
        bool allDone = true;
        for (size_t i = 0; i < driveMotors.size(); i++) {
            if (!driveMotors[i].isDone()) allDone = false;
        }
        if (allDone) break;
        vex::wait(10, vex::timeUnits::msec);
    }
    hardStop();
}


void StraightAuton::drive(double rotations, double speed, double timeoutMs) {
    spinSides(rotations, rotations, speed, timeoutMs);
}

void StraightAuton::turn(double rotations, double speed, double timeoutMs) {
    spinSides(rotations, -rotations, speed, timeoutMs);
}

void StraightAuton::intakeFor(double speed, double timeMs) {
    intake(speed);
    vex::wait(timeMs, vex::timeUnits::msec);
    intake(0);
}

void StraightAuton::liftFor(double speed, double timeMs) {
    lift(speed);
    vex::wait(timeMs, vex::timeUnits::msec);
    lift(0);
}

void StraightAuton::clawFor(double speed, double timeMs) {
    claw(speed);
    vex::wait(timeMs, vex::timeUnits::msec);
    claw(0);
}


void StraightAuton::run() {
    // Auton code here.
}
