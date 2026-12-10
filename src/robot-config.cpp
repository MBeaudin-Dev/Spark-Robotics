#include "vex.h"

using namespace vex;

/*---------------------------------------------------------------------------*/
/*                              Robot Devices                                */
/*                                                                           */
/*  Define every device here, and declare it with extern in                  */
/*  include/robot-config.h.                                                  */
/*---------------------------------------------------------------------------*/
brain Brain;
controller Controller1 = controller(primary);

// Example:
// motor LeftMotor = motor(PORT1, ratio18_1, false);
// motor RightMotor = motor(PORT2, ratio18_1, true);

// TEMPLATE: add every motor on your robot here. This is called when a
// practice match period ends so the robot does not keep moving after time
// runs out.
void stopAllMotors() {
  // Example:
  // LeftMotor.stop();
  // RightMotor.stop();
}
