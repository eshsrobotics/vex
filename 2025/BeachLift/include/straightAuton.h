#ifndef STRAIGHT_AUTON_H
#define STRAIGHT_AUTON_H

// Simple auton: no odometry, no splines.
// Every move is "spin the wheels THIS many rotations at THIS speed".
// 1 rotation = 1 full turn of the drive MOTOR.
class StraightAuton {
public:
    // Positive rotations = forward, negative = backward. speed = 0 to 100 %.
    void drive(double rotations, double speed, double timeoutMs);

    // Turn in place. Positive rotations = turn right, negative = turn left.
    void turn(double rotations, double speed, double timeoutMs);

    // Run a mechanism for a set time. Negative speed = other direction.
    void intakeFor(double speed, double timeMs);
    void liftFor(double speed, double timeMs);
    void clawFor(double speed, double timeMs);

    // Your route goes in here.
    void run();

private:
    void spinSides(double leftRotations, double rightRotations,
                   double speed, double timeoutMs);
    void waitForDrive(double timeoutMs);
};

#endif
