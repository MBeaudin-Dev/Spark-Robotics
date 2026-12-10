#pragma once

using namespace vex;

/*---------------------------------------------------------------------------*/
/*                              Robot Devices                                */
/*                                                                           */
/*  Declare every device here with extern, and define it in                  */
/*  src/robot-config.cpp.                                                    */
/*---------------------------------------------------------------------------*/
extern brain Brain;
extern controller Controller1;

void stopAllMotors();
