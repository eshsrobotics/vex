#include "vex.h"
#include "hardware.h"



using namespace vex;

// A global instance of competition
competition Competition;


/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       Eugen                                                     */
/*    Created:      11/23/2026, 5:33:33 PM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/


// define your global instances of motors and other devices here

/*---------------------------------------------------------------------------*/
/*                          Pre-Autonomous Functions                         */
/*                                                                           */
/*  You may want to perform some actions before the competition starts.      */
/*  Do them in the following function.  You must return from this function   */
/*  or the autonomous and usercontrol tasks will not be started.  This       */
/*  function is only called once after the V5 has been powered on and        */
/*  not every time that the robot is disabled.                               */
/*---------------------------------------------------------------------------*/

void pre_auton(void) {

  // All activities that occur before the competition starts
  // Example: clearing encoders, setting servo positions, ...

 

  //createDriveMotors({vex::PORT0, vex::PORT1, vex::PORT2, -vex::PORT3, -vex::PORT4, -vex::PORT5}); // Replace with your actual motor ports

  createDriveMotors({1, 2, 3, -4, -5, -6});   // left side, then right side
  
  
  //other side
  
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              Autonomous Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous phase of   */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void autonomous(void) {
  // ..........................................................................
  // Insert autonomous user code here.
  // ..........................................................................
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void usercontrol(void) {
  // User control code here, inside the loop
  //const double intakeSpeed = 50.0;   // percent, up to 100

  controller userController;

  while (1) {
    // This is the main execution loop for the user control program.
    // Each time through the loop your program should update motor + servo
    // values based on feedback from the joysticks.

    // ........................................................................
    // Insert user code here. This is where you use the joystick values to
    // update your motors, etc.
    // ........................................................................
      
      double controllerAxis3 = userController.Axis3.position();
      double controllerAxis4 = userController.Axis4.position();

      arcadeDrive(controllerAxis3, controllerAxis4);   // forward, then turn

      if (userController.ButtonX.pressing()) {
          intake(intakeSpeed);  // X = intake (in)
      } else if (userController.ButtonY.pressing()) {
          intake(-intakeSpeed); // Y = outtake (out)
      } else {
          intake(0);            // Stop intake
      }

      if (userController.ButtonL1.pressing()) {
          lift(liftSpeed);  // L1 = lift up
      } else if (userController.ButtonL2.pressing()) {
          lift(-liftSpeed); // L2 = lift down
      } else {
          lift(0);          // Stop lift
      }


    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
}

//
// Main will set up the competition functions and callbacks.
//
int main() {

  pre_auton();
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  
  Competition.drivercontrol(usercontrol);

  // Run the pre-autonomous function.
  //pre_auton();

  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);
  }
}
