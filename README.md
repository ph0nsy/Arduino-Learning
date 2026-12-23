# Arduino Template

This repository started as a personal log for experimenting with Arduino fundamentals and hardware circuits, and has evolved into a reusable template with example projects built on top of shared sensor/actuator wrappers and a common `Project` base struct.

## Template Structure

* **Core Project Base (`project.h`):** Defines `Project` with virtual `SetUp()` and `Loop()` hooks and shared constants. This way, each example or new project follows a consistent structure.
* **Hardware Wrappers (`sensors/`):** Reusable structs for components including `LED`, `LED_RGB`, `Buzzer`, `Joystick`, `Photoresistor`, `Potentiometer`, `Pushbutton`, `Servo180`, and `Servo360`.
* **Example Projects (`projects/`):** Ready-made `Project` implementations demonstrating how components can be used together.

### Using This as a Template

1. Create a new project header inheriting from `Project` (`project.h`) and include only the component headers you need.
2. Configure pins and initial states inside `SetUp()`, then put recurring hardware logic inside `Loop()`.
3. Check the sensor and project indexes for pin usage, constants, and include-order details (for example, including `rgb.h` or `buzzer.h` before `potentiometer.h` when using `readColor()` or `readBuzzer()`).

---

## Examples in `projects/`

Alongside the documented sections above, the `projects/` folder contains additional ready-to-run examples using the same `Project` template:
| Project | Description |
|:-:|:-:|
| `pushbutton_controlled_led.h` | Toggle LED on button release |
| `pushbuttons_dimmable_led.h` | Step LED brightness with left/right buttons and buzzer endpoint feedback |
| `rgb_led.h` | Set RGB channels via `Serial` input |
| `photoresistor_controlled_buzzer.h` | Modulate buzzer downtime from light |
| `potentiometer_controlled_buzzer.h` | Modulate buzzer downtime from potentiometer |
| `joystick_controlled_servo.h` | Control a servo from joystick X/Y deflection |
| `photoresistor_servomotor_con.h` | Interpolate `Servo180` angles from photoresistor readings |

## Getting Started

The template uses PlatformIO instead of the Arduino IDE, either from the VS Code extension or from the pio command line tool.

- [PlatformIO Quick Start for VS Code](https://docs.platformio.org/en/latest/integration/ide/vscode.html)
- [`platformio.ini` reference](https://docs.platformio.org/en/latest/projectconf/index.html)

PlatformIO compiles `src/main.cpp` as regular C++ instead of an `.ino` sketch, so `Arduino.h` must be included explicitly and functions must be declared before they are used. The entry point creates the chosen project and forwards setup() and loop() to it:

```cpp
#include <Arduino.h>
#include <projects/my_project.h>

MyProject project;

void setup() { 
    Serial.begin(BAUD_RATE); 
    project.SetUp(); 
}

void loop() { project.Loop(); }
```

With `include/projects/my_project.h` following the template:

```cpp
#pragma once
#include <project.h>
#include <sensors/led.h>
 
struct MyProject : public Project {
private:
  LED m_led;
 
public:
  void SetUp() override {
    m_led.attach(13); 
  }

  void Loop() override {
    m_led.toggleLED();
    delay(500);
  }
};
```

### Building and Uploading
 
| VS Code (PlatformIO) | Command line |
|:-|:-|
| Build | `pio run` |
| Upload | `pio run -t upload` |
| Monitor | `pio device monitor` |
| Clean | `pio run -t clean` |


## Design Tools

-  [Circuit Diagram](https://www.circuit-diagram.org/)
-  [Wokwi](https://wokwi.com/)
-  [Circuito.io](https://www.circuito.io/app)
-  [Cirkit Designer](https://app.cirkitdesigner.com/)

## Special Thanks

- Paul McWhorter's [_New Arduino Tutorials_](https://www.youtube.com/playlist?list=PLGs0VKk2DiYw-L-RibttcvK-WBZm8WLEP) YouTube series.