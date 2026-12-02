#include "vex.h"
#include "hardware.h"
#include "splineAuton.h"
#include <cmath>

// ===== CHANGE THESE FOR YOUR ROBOT =====
static const double WHEEL_DIAMETER = 3.25;   // inches
static const double GEAR_RATIO     = 0.75;    // wheel turns per motor turn
static const double TRACK_WIDTH    = 10.5;   // inches, left wheels to right wheels
static const double SPLINE_PI      = 3.14159265358979;

// Point on the curve at t (0 = start, 1 = end)
static double bezier(double a, double b, double c, double d, double t) {
    double u = 1.0 - t;
    return u*u*u*a + 3*u*u*t*b + 3*u*t*t*c + t*t*t*d;
}

double SplineAuton::inchesToRotations(double inches) {
    return inches / (SPLINE_PI * WHEEL_DIAMETER * GEAR_RATIO);
}

// Average motor rotations on one side (first half of driveMotors = left)
double SplineAuton::sideRotations(bool left) {
    size_t half = driveMotors.size() / 2;
    size_t first = left ? 0 : half;
    double total = 0;
    for (size_t i = first; i < first + half; i++) {
        total += driveMotors[i].position(vex::rotationUnits::rev);
    }
    return total / half;
}

// Spin one side. Negative speed = backward.
void SplineAuton::spinSide(bool left, double speed) {
    size_t half = driveMotors.size() / 2;
    size_t first = left ? 0 : half;
    for (size_t i = first; i < first + half; i++) {
        driveMotors[i].spin(vex::directionType::fwd, speed, vex::velocityUnits::pct);
    }
}

bool SplineAuton::follow(SplinePoint p0, SplinePoint p1, SplinePoint p2, SplinePoint p3,
                         double maxSpeed, double timeoutMs) {
    for (size_t i = 0; i < driveMotors.size(); i++) {
        driveMotors[i].resetPosition();          // count from 0
    }

    double leftTarget = 0, rightTarget = 0;      // total rotations so far
    double heading = 0;                          // radians, starts facing +y
    double lastX = p0.x, lastY = p0.y;
    vex::timer clock;

    for (int i = 1; i <= PIECES; i++) {
        // 1. Find the next small piece of the curve
        double t = (double)i / PIECES;
        double x = bezier(p0.x, p1.x, p2.x, p3.x, t);
        double y = bezier(p0.y, p1.y, p2.y, p3.y, t);
        double dx = x - lastX;
        double dy = y - lastY;
        double length = std::sqrt(dx*dx + dy*dy);
        lastX = x;
        lastY = y;
        if (length < 0.001) continue;

        // 2. How much the curve bends on this piece (right = positive)
        double newHeading = std::atan2(dx, dy);
        double bend = newHeading - heading;
        while (bend >  SPLINE_PI) bend -= 2 * SPLINE_PI;
        while (bend < -SPLINE_PI) bend += 2 * SPLINE_PI;
        heading = newHeading;

        // 3. Outer wheels travel farther than inner wheels on a curve
        double leftMove  = inchesToRotations(length + bend * TRACK_WIDTH / 2.0);
        double rightMove = inchesToRotations(length - bend * TRACK_WIDTH / 2.0);
        leftTarget  += leftMove;
        rightTarget += rightMove;

        // 4. Side with farther to go gets maxSpeed, the other side is
        //    slowed down so both finish this piece at the same time
        double bigger = std::fmax(std::fabs(leftMove), std::fabs(rightMove));
        spinSide(true,  maxSpeed * leftMove  / bigger);
        spinSide(false, maxSpeed * rightMove / bigger);

        // 5. Wait until the side with farther to go reaches its target
        bool leftLeads = std::fabs(leftMove) >= std::fabs(rightMove);
        double move   = leftLeads ? leftMove   : rightMove;
        double target = leftLeads ? leftTarget : rightTarget;
        while (true) {
            if (clock.time(vex::timeUnits::msec) > timeoutMs) {
                hardStop();
                return false;                    // ran out of time
            }
            double pos = sideRotations(leftLeads);
            if (move > 0 ? pos >= target : pos <= target) break;
            vex::wait(5, vex::timeUnits::msec);
        }
    }

    hardStop();
    return true;
}

// ===== YOUR ROUTE =====
void SplineAuton::run() {
    if (driveMotors.size() != 6) {
        Brain.Screen.printAt(10, 130, "Auton setup error");
        return;
    }

    intake(intakeSpeed * 0.5);
    //bool ok = follow({0, 0}, {0, 16}, {24, 20}, {24, 36}, 40, 5000);
    bool ok = follow({0, 0}, {0, 8}, {8, 12}, {12, 16}, 40, 5000);
    intake(0);
    if (!ok) return;                             // stop auton if the move failed
}
