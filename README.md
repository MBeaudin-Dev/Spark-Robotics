# RECF Competition Template

This template allows teams to switch between auto and user control and stops the robot after auto and usercontrol periods are over. Press **A** on the controller to run autonomous for 15 seconds. Press **A** again to run driver control for 1:45. When each period ends, the robot be disabled. 

This guide shows how to implement the template with an existing project.

---

## Step 1: Set up `robot-config.h` and `robot-config.cpp`

These two files hold your robot's devices

Each device goes in both files:

| File | What goes in it | Example |
|---|---|---|
| `src/robot-config.cpp` | The **definition**, which creates the device and sets its port, gear ratio and direction. | `motor LeftMotor = motor(PORT1, ratio18_1, false);` |
| `include/robot-config.h` | The **declaration**, written with `extern`, which lets other files use the device without creating a second copy of it. | `extern motor LeftMotor;` |



The timer expects the brain to be named `Brain` and the controller to be named `Controller1`.

**`include/robot-config.h`**

```cpp
using namespace vex;

extern brain Brain;
extern controller Controller1;
extern motor LeftMotor;
extern motor RightMotor;

void stopAllMotors();
```

**`src/robot-config.cpp`**

```cpp
#include "vex.h"

using namespace vex;

brain Brain;
controller Controller1 = controller(primary);
motor LeftMotor = motor(PORT1, ratio18_1, false);
motor RightMotor = motor(PORT2, ratio18_1, true);

void stopAllMotors() {
  LeftMotor.stop();
  RightMotor.stop();
}
```

To add a new device:

1. Define it in `robot-config.cpp`, e.g. `motor Intake = motor(PORT3, ratio6_1, false);`
2. Declare it in `robot-config.h`, e.g. `extern motor Intake;`
3. If it's a motor, add `Intake.stop();` to `stopAllMotors()` (see Step 5).

If your project defines its devices at the top of `main.cpp` instead, copy [include/robot-config.h](include/robot-config.h) and [src/robot-config.cpp](src/robot-config.cpp) into your project. Then move each device definition from `main.cpp` into `robot-config.cpp`, and add a matching `extern` line to `robot-config.h`. Delete the definitions from `main.cpp` afterwards, or the build will fail with "multiple definition" errors.

---

## Step 2: Add `match-control.h`

Copy [include/match-control.h](include/match-control.h) into your project's `include/` folder.

```cpp
using namespace vex;

// No field: press A to run autonomous for 0:15, then A again to run
// usercontrol for 1:45, forever.
void runTimerControl();

// Defined in main.cpp.
void run_autonomous();
void run_usercontrol();
```

The last two lines tell the timer which functions to run. If your functions have other names (VEXcode's default names are `autonomous` and `usercontrol`)

- Rename your functions to `run_autonomous` and `run_usercontrol`.

---

## Step 3: Add `match-control.cpp`

Copy [src/match-control.cpp](src/match-control.cpp) into your project's `src/` folder.

---

## Step 4: Include `robot-config.h` and `match-control.h` in `vex.h`

Open `include/vex.h` and make sure it includes `robot-config.h`, then add `#include "match-control.h"` **below** it:

```cpp
#include "v5.h"
#include "v5_vcs.h"

// vex.h includes robot-config.h, so any file with #include "vex.h" can use your devices.
#include "robot-config.h"
#include "match-control.h"
```

The order matters because `match-control.h` uses the devices declared in `robot-config.h`.

---

## Step 5: Add the `stopAllMotors` function

When a period ends, the timer stops the autonomous or driver control code. `stopAllMotors` stops every motor so the robot doesn't drive off after time runs out.

**In `include/robot-config.h`**, add this line under your device declarations:

```cpp
void stopAllMotors();
```

**In `src/robot-config.cpp`**, add the function under your device definitions. List **every** motor and motor group on your robot:

```cpp
void stopAllMotors() {
  LeftMotor.stop();
  RightMotor.stop();
  Intake.stop();
  // ...add every other motor here
}
```

If you add a motor to your robot later, add it to this function too.

---

## Step 6: Change the `main` function

VEXcode's default `main` sets up competition callbacks like this:

```cpp
competition Competition;

int main() {
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  pre_auton();

  while (true) {
    wait(100, msec);
  }
}
```

Replace it with:

```cpp
int main() {
  pre_auton();
  runTimerControl();
}
```

Your autonomous and driver control functions stay the same, apart from any renaming you did in Step 2. They must be defined in `main.cpp` (or another `.cpp` file) because `match-control.h` declares them.

---
