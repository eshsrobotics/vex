//THIS IS EXPIREMNTAL AND NOT TESTED YET. It is going to be used for auton that uses splines.

#include "vex.h"
#include "hardware.h"
#include "auton.h"
#include <cmath>

// constants (replace later)
const double WHEEL_DIAMETER = 3.25;   // inches
const double GEAR_RATIO     = 1.0;    // wheel turns per motor turn
const double TRACK_WIDTH    = 12.0;   // inches, left to right wheels
const bool   USE_IMU        = false;  // true if you have an Inertial Sensor
vex::inertial imu(9);                 // index 9 = port 10

// tuning
const double LOOKAHEAD = 8.0;         // inches
const double MIN_SPEED = 10.0;        // percent
const double TURN_KP   = 0.4;

const double AUTON_PI = 3.14159265358979;
const int N = 100;                    // pieces per curve

static double robotX, robotY, heading;
static double startLeft, startRight, lastLeft, lastRight;

// placeholers
static void autonLift() {
    // TODO: add lift movement once the lift code works
}

static void autonClaw() {
    // TODO: add claw code once there is a claw
}

// postion tracking
static double sideInches(int first) {
    double degrees = 0;
    for (int i = first; i < first + 3; i++) {
        degrees += driveMotors[i].position(vex::rotationUnits::deg);
    }
    return (degrees / 3.0) / 360.0 * GEAR_RATIO * AUTON_PI * WHEEL_DIAMETER;
}

static double dist(double x, double y) { return std::sqrt(x*x + y*y); }

void calibrateSensors() {             // keep the robot still
    if (USE_IMU && imu.installed()) {
        imu.calibrate();
        while (imu.isCalibrating()) {
            vex::wait(20, vex::timeUnits::msec);
        }
    }
}

static void resetPose() {             // current spot is (0, 0), facing +y
    if (USE_IMU) imu.resetRotation();
    robotX = robotY = heading = 0;
    startLeft = lastLeft = sideInches(0);
    startRight = lastRight = sideInches(3);
}

static void updatePose() {
    double left = sideInches(0);
    double right = sideInches(3);
    double distance = ((left - lastLeft) + (right - lastRight)) / 2.0;

    double newHeading;                // radians, clockwise is positive
    if (USE_IMU) {
        newHeading = imu.rotation(vex::rotationUnits::deg) * AUTON_PI / 180.0;
    } else {
        newHeading = ((left - startLeft) - (right - startRight)) / TRACK_WIDTH;
    }

    double middle = (heading + newHeading) / 2.0;
    robotX += distance * std::sin(middle);
    robotY += distance * std::cos(middle);

    heading = newHeading;
    lastLeft = left;
    lastRight = right;
}

// spline (forward only)
static double bezier(double a, double b, double c, double d, double t) {
    double u = 1.0 - t;
    return u*u*u*a + 3*u*u*t*b + 3*u*t*t*c + t*t*t*d;
}

static bool followSpline(Point p0, Point p1, Point p2, Point p3,
                         double maxSpeed, double timeoutMs) {
    Point path[N + 1];
    double length[N + 1];
    length[0] = 0;
    for (int i = 0; i <= N; i++) {
        double t = (double)i / N;
        path[i].x = bezier(p0.x, p1.x, p2.x, p3.x, t);
        path[i].y = bezier(p0.y, p1.y, p2.y, p3.y, t);
        if (i > 0) {
            length[i] = length[i-1] + dist(path[i].x - path[i-1].x,
                                           path[i].y - path[i-1].y);
        }
    }

    // Direction at the end of the curve
    double endX = p3.x - path[N-1].x;
    double endY = p3.y - path[N-1].y;
    double endSize = dist(endX, endY);
    if (endSize < 0.000001) return false;
    endX /= endSize;
    endY /= endSize;

    int closest = 0;
    bool finished = false;
    vex::timer clock;

    while (clock.time(vex::timeUnits::msec) < timeoutMs) {
        updatePose();

        int searchEnd = closest + 10;
        for (int i = closest + 1; i <= searchEnd && i <= N; i++) {
            if (dist(path[i].x - robotX, path[i].y - robotY) <
                dist(path[closest].x - robotX, path[closest].y - robotY)) {
                closest = i;
            }
        }

        double toEnd = dist(p3.x - robotX, p3.y - robotY);
        double past = (robotX - p3.x)*endX + (robotY - p3.y)*endY;
        if (closest > 80 && (toEnd < 1.0 || past >= 0)) {
            finished = true;
            break;
        }

        // Pick a target ahead on the path
        int ahead = closest;
        while (ahead < N && dist(path[ahead].x - robotX,
                                 path[ahead].y - robotY) < LOOKAHEAD) {
            ahead++;
        }
        Point target = path[ahead];
        double gap = dist(target.x - robotX, target.y - robotY);
        if (ahead == N && gap < LOOKAHEAD) {
            target.x += endX * (LOOKAHEAD - gap);
            target.y += endY * (LOOKAHEAD - gap);
        }

        // Steer along an arc toward the target
        double dx = target.x - robotX;
        double dy = target.y - robotY;
        double sideways = dx*std::cos(heading) - dy*std::sin(heading);
        double d2 = dx*dx + dy*dy;
        double curvature = d2 > 0.01 ? 2.0 * sideways / d2 : 0;

        double speed = (length[N] - length[closest]) * 4.0;
        if (speed > maxSpeed) speed = maxSpeed;
        if (speed < MIN_SPEED) speed = MIN_SPEED;

        double turn = speed * curvature * TRACK_WIDTH / 2.0;

        double biggest = speed + std::fabs(turn);
        if (biggest > maxSpeed) {
            speed *= maxSpeed / biggest;
            turn *= maxSpeed / biggest;
        }

        arcadeDrive(speed, turn);
        vex::wait(10, vex::timeUnits::msec);
    }

    hardStop();
    return finished;
}

// turning
// 0 = starting direction, 90 = right, -90 = left
static bool turnTo(double targetDeg, double timeoutMs) {
    vex::timer clock;
    int settled = 0;

    while (clock.time(vex::timeUnits::msec) < timeoutMs && settled < 10) {
        updatePose();
        double error = targetDeg - heading * 180.0 / AUTON_PI;
        while (error > 180)  error -= 360;
        while (error < -180) error += 360;

        double turn = error * TURN_KP;
        if (turn > 30) turn = 30;
        if (turn < -30) turn = -30;

        if (std::fabs(error) < 2.0) {
            turn = 0;
            settled++;
        } else {
            settled = 0;
            if (turn > 0 && turn < 8) turn = 8;
            if (turn < 0 && turn > -8) turn = -8;
        }

        if (turn == 0) hardStop();
        else arcadeDrive(0, turn);

        vex::wait(10, vex::timeUnits::msec);
    }

    hardStop();
    return settled >= 10;
}

// auton route (Test as of now)
void runAuton() {
    if (driveMotors.size() != 6 || (USE_IMU && !imu.installed())) {
        Brain.Screen.printAt(10, 130, "Auton setup error");
        return;
    }
    resetPose();

    intake(intakeSpeed * 0.5);
    bool ok = followSpline({0, 0}, {0, 16}, {24, 20}, {24, 36}, 25, 5000); //test spline (not yet tested)
    intake(0);
    if (!ok) return;                  // end auton if the move failed

    autonLift();
    autonClaw();

    if (!turnTo(90, 2500)) return;    // face right

    intake(-intakeSpeed * 0.5);       // outtake
    vex::wait(1000, vex::timeUnits::msec);
    intake(0);
}