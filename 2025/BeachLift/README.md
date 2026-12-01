# VEX Team A 2026-2027 VEX Overide
## Subsystems
- Drivebase
  - 4x 11W motors
  - 2x 5.5W motors
- Intake
  - 5.5W motor
- Claw
  - 5.5W
  - Pneumatics
- Lift
  - 2x 11W motors
## Controller Sytles
- Arcade Drive
  - When driveMode is set to 1
  - Default drive until otherwise.
- Reverse S Drive
  - When driveMode is set to 2
- Ashen Drive
  - When driveMode is set to 3
## Controls
- Axis 3 (up) -> forward
- Axis 3 (down) -> backward
- Axis 4 (right) -> turn right
- Axis 4 (left) -> turn left
- L1 -> lift up
- L2 -> lift down
- Button X -> intake
- Button Y -> outtake
- Axis 2 (up) -> handbrake
## Extra Notes
- Front is the side with intake.
- Screen has if claw is open or closed
## AUTON
- Expirmental auton that uses splines 
- Uses motor encoding for basic odom for splines
  - Parameters for spline method followSpline(start, control1, control2, end, maxSpeed, timeoutMs);
  - x and y is in inches, x is postive right, y is postive forward. Is not effected by rotation
  - Start is where the robot is at the start, written as point like {x,y}
  - Control 1 is the direction the robot leaves in, also written like {x,y}
  - Control 2 is the direction the robot ends in, also written like {x,y}
  - End is the point where the robot ends, also written like {x,y} 
  - maxSpeed the fastest motor speed as a percentage
  - timeout is the longest the motor can run for in ms
  - for turning, first param is the the direction it faces, time is same as timeoutMs
- Including normal straight direction auton as well
