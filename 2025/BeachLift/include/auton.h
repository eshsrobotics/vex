#ifndef AUTON_H
#define AUTON_H

struct Point { double x, y; };   // inches: +x is right, +y is forward

void calibrateSensors();
void runAuton();

enum class AutonOperationType {
    drive,
    turm,
    lift,
    claw,
    intake
};

#endif