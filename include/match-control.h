#pragma once

using namespace vex;

extern competition Competition;

bool checkCompetitionConnected();

// No field: press A to run autonomous for 0:15, then A again to run
// usercontrol for 1:45, forever.
void runTimerControl();

// Defined in main.cpp.
void autonomous();
void usercontrol();
