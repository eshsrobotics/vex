#ifndef SPLINE_AUTON_H
#define SPLINE_AUTON_H

// Inches: +x is right, +y is forward. The robot starts at p0 facing +y.
struct SplinePoint { double x, y; };

// Spline auton with NO odometry.
// The curve is turned into left/right wheel rotations before the robot
// moves, then played back. It never checks where the robot actually is.
class SplineAuton {
public:
    // Drive a curve from p0 to p3. p1 and p2 pull the curve toward them.
    // maxSpeed = 0 to 100 %. Returns false if it ran out of time.
    bool follow(SplinePoint p0, SplinePoint p1, SplinePoint p2, SplinePoint p3,
                double maxSpeed, double timeoutMs);

    // Your route goes in here.
    void run();

private:
    static const int PIECES = 50;   // how many small pieces the curve is cut into

    double inchesToRotations(double inches);
    double sideRotations(bool left);
    void spinSide(bool left, double speed);
};

#endif
