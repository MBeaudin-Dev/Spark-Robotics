#include "vex.h"

using namespace vex;

bool checkCompetitionConnected() {
  return Competition.isCompetitionSwitch() || Competition.isFieldControl(); //Checks if competition switch is connected
}

void runTimerControl() {
  while (true) {
    //Wait for A to be pressed and released, then run autonomous for 0:15.
    waitUntil(Controller1.ButtonA.pressing());
    waitUntil(!Controller1.ButtonA.pressing());

    Brain.Screen.clearScreen();
    Brain.Screen.printAt(10, 20, "Autonomous"); //Prints "Autonomous" on the brain screen.
    thread autoThread = thread(run_autonomous); //Run Autonomous
    wait(15000, msec);
    autoThread.interrupt(); //Stop Autonomous after 15 seconds
    stopAllMotors();

    //Wait for A to be pressed and released, then run driver control for 1:45.
    waitUntil(Controller1.ButtonA.pressing());
    waitUntil(!Controller1.ButtonA.pressing()); 

    Brain.Screen.clearScreen();
    Brain.Screen.printAt(10, 20, "Driver Control"); //Prints "Driver Control" on the brain screen
    thread driverThread = thread(run_usercontrol); //Run Driver Control
    wait(105000, msec);
    driverThread.interrupt(); //Stop Driver Control after 1:45
    stopAllMotors();
  }
}
