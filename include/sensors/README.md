# Sensors

## LED

| Sensor Information | _`LED`_ |
|:-:|:-:|
| **Filename** | `led.h` |
| **Includes** | `Arduino.h`, `pin.h` |
| **Prerequisites** | None |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>0</td></tr> <tr><td>OUTPUT</td><td>1</td></tr></table> |

![LED diagram](/assets/sensors/LED_diag.png)

> 📋 **Note**
>
> On an interesting note, if hooked on an oscilloscope, `alalogWrite()` (used within `setState_Analog()`) seems that the average LED circuit tries to give, rather the exact value from 0 to 255, the average voltage output using the minimum and maximum possible (however, we won't be able to see it).
>
> For example, for 127:
>  - Half the time it will be the maximum
>  - Half the time it will be minimum
>
> Or, for 64:
>  - A quarter of the time it will be the maximum
>  - Three quarters it will be the minimum

### Constants

| Name | Value | Description |
|:-|:-:|:-|
| **`LED_GROWTH_STEP`** | 5 | Used in `grow()` and `shrink()` |
| **`MORSE_DOT`** | 100 | Used in `dot()` as the delay value. |
| **`MORSE_LINE`** | 500 | Used in `line()` as the delay value. |
| **`WORD_DELAY`** | 400 | Used in between words as the delay value (after the delay inside `dot()` or `line()`). |

### Types

There only type within this file is the `LED` struct which holds information about the LED pin (`Pin m_pin`) and it's value (`uint8_t m_state`). We can create a LED either via the constructor definition `LED (_pin, _initialState = 0)` or using the default constructor and then running `attach (_pin, _initialState = 0)` on `setup()`.

#### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `getPin()` | N/A | `Pin` | Returns the pin owned by this LED. |
| `getState_Analog()` | N/A | `uint8_t` | Returns the current state of the LED. |
| `getState_Digital()` | N/A | `bool` | Returns the current state of the LED. |
| `grow()` | N/A | `void` | Adds `LED_GROWTH_STEP` the value of the LED state. |
| `shrink()` | N/A | `void` | Reduces the value of the LED state by `LED_GROWTH_STEP`. |
| `setLED_Analog()` | `uint8_t _state` | `void` | Sets the LED to a value from 0 to 255. |
| `setLED_Digital()` | `bool _state` | `void` | Sets the LED state to true (`HIGH`) or false (`LOW`). |
| `toggleLED()` | N/A | `void` | Changes the current state of the LED to the opposite one (from `LOW` to `HIGH` or viceversa). |
| `flash_LED()` | `int _duration`, `int _downtime` | `void` | Flashes a LED for a duration and sets a downtime until the next flash (`_downtime` is equal to `_duration` if not specified). |
| `dot()` | N/A | `void` | Flashes a LED for the duration of `MORSE_DOT`. |
| `line()` | N/A | `void` | Flashes a LED for the duration of `MORSE_LINE`. |

---

## RGB LED

| Sensor Information | _`LED_RGB`_ |
|:-:|:-:|
| **Filename** | `led_rgb.h` |
| **Includes** | `rgb.h`, `hashmap.h`, `sensors/led.h` |
| **Prerequisites** | None |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>0</td></tr> <tr><td>OUTPUT</td><td>3</td></tr></table> |

![LED diagram](/assets/sensors/RGB_LED_diag.png)

### Types

The `LED_RGB` struct manages three `LED` instances stored in a `Map<LED>` under `"r"`, `"g"`, and `"b"`. You can initialize it with `LED_RGB(_pinR, _pinG, _pinB, _initialColor)` or default-construct it and call `attach(_pinR, _pinG, _pinB, _initialColor)` in `setup()`.

#### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _pinR`, `uint8_t _pinG`, `uint8_t _pinB`, `RGB _initialColor` | `void` | Attaches the red, green, and blue LED pins with their initial colors. |
| `getChannel()` | `const char* _chnl`, `bool bReadAnalog` | `int` | Returns the analog (`true` by default) or digital (`false`) state of the specified channel (`"r"`, `"g"`, or `"b"`). |
| `setColorChannel()` | `const char* _chnl`, `int _val` | `void` | Sets the analog value of the specified color channel. |
| `toggleLED()` | `const char* _chnl` | `void` | Toggles the state of the specified color channel between `LOW` and `HIGH`. |

---

## Buzzer

![Buzzer diagram](/assets/sensors/Buzzer_diag.png)

### Active Buzzer

| Sensor Information | _`BuzzerActv`_ |
|:-:|:-:|
| **Filename** | `buzzer_active.h` |
| **Includes** | `Arduino.h`, `pin.h` |
| **Prerequisites** | None |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>0</td></tr> <tr><td>OUTPUT</td><td>1</td></tr></table> |

#### Constants

| Name | Value | Description |
|:-|:-:|:-|
| **`MIN_BUZZ`** | `60.f` | Minimum buzz boundary constant. |
| **`MAX_BUZZ`** | `10000.f` | Default downtime value and maximum buzz boundary constant. |

#### Types

The `BuzzerActv` struct holds a `Pin m_pin` and an `int m_downtime` (in microseconds). It can be constructed with `BuzzerActv(_pin, _downtime = MAX_BUZZ)` or default-constructed and initialized via `attach(_pin, _downtime = MAX_BUZZ)` in `setup()`.

##### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _pin`, `int _downtime` | `void` | Configures the buzzer pin as `OUTPUT` and sets `_downtime` (`MAX_BUZZ` by default). |
| `getDowntime()` | N/A | `int` | Returns the current downtime value in microseconds. |
| `setDowntime()` | `int _downtime` | `void` | Updates the downtime value in microseconds. |
| `buzzActive()` | N/A | `void` | Pulses the pin `HIGH` and `LOW`, delaying `m_downtime` microseconds after each state change. |

---

### Passive Buzzer

| Sensor Information | _`BuzzerPssv`_ |
|:-:|:-:|
| **Filename** | `buzzer_passive.h` |
| **Includes** | `Arduino.h`, `pin.h` |
| **Prerequisites** | None |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>0</td></tr> <tr><td>OUTPUT</td><td>1</td></tr></table> |

> 📋 **Note**
>
> In `setTone(ENote _note, uint8_t _octave)`, `_note / 12` performs integer division because `ENote` is a signed 8-bit integer (`int8_t`), so non-zero note offsets evaluate to `0` before powering `2`. Also, calling `playTone(_duration)` with a non-zero `_duration` leaves `m_isPlaying` as `false`.

#### Constants & Enums

| Name | Value | Description |
|:-|:-:|:-|
| **`MIN_HZ`** | `31U` | Minimum frequency floor (in Hz) enforced by `setTone(uint16_t _hz)` and default initial tone. |
| **`A4_HZ`** | `440U` | Reference frequency (in Hz) for note `A` in octave `4`. |
| **`NOTE2HZ(_nt, _octv)`** | `A4_HZ * pow(2, (float)(_nt/12)) * pow(2, (_octv-4))` | Macro converting a note offset and octave into a frequency value. |
| **`ENote`** | `int8_t` enum | Semitone offsets relative to `A` (`C = -9`, `Csharp = -8`, `D = -7`, `Dsharp = -6`, `E = -5`, `F = -4`, `Fsharp = -3`, `G = -2`, `Gsharp = -1`, `A = 0`, `Asharp = 1`, `B = 2`). |

#### Types

The `BuzzerPssv` struct manages a `Pin m_pin`, a target tone in hertz (`uint16_t m_tone = MIN_HZ`), and a playback flag (`bool m_isPlaying = false`). Initialize it with `BuzzerPssv(_pin, _hz = MIN_HZ)` or default-construct it and call `attach(_pin, _hz = MIN_HZ)` in `setup()`.

##### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _pin`, `uint16_t _hz` | `void` | Configures the buzzer pin as `OUTPUT` and sets the initial frequency (`MIN_HZ` by default). |
| `getTone()` | N/A | `uint16_t` | Returns the configured tone frequency in hertz (`m_tone`). |
| `setTone()` | `uint16_t _hz` | `void` | Clamps `_hz` to at least `MIN_HZ`, updates `m_tone`, and replays the tone if currently playing. |
| `setTone()` | `ENote _note`, `uint8_t _octave` | `void` | Converts the given note and octave via `NOTE2HZ` and forwards the rounded frequency to `setTone(uint16_t)`. |
| `isPlaying()` | N/A | `bool` | Returns `true` if continuous tone playback (`m_isPlaying`) is active. |
| `stopTone()` | N/A | `void` | Stops tone output via `noTone()` and sets `m_isPlaying` to `false`. |
| `playTone()` | `uint32_t _duration` | `void` | Plays `m_tone` continuously (setting `m_isPlaying = true`) when `_duration` is `0`, or plays for `_duration` milliseconds via `tone()`. |

---

## Joystick

| Sensor Information | _`Joystick`_ |
|:-:|:-:|
| **Filename** | `joystick.h` |
| **Includes** | `Arduino.h`, `hashmap.h`, `sensors/pushbutton.h` |
| **Prerequisites** | `Pushbutton` (`sensors/pushbutton.h`) |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><tr><td>INPUT</td><td>2 regular (analog axes) <br/> 1 INPUT_PULLUP (switch)</td></tr> <tr><td>OUTPUT</td><td>0</td></tr></table> |

![Joystick diagram](/assets/sensors/Joystick_diag.png)

> 📋 **Note**
>
> `getOY()` inverts the analog reading (`MAX_AXIS - analogRead(...)`) so upward movement maps to a more natural positive direction.

### Constants

| Name | Value | Description |
|:-|:-:|:-|
| **`DEADZONE`** | `0.15f` | Normalized magnitude threshold below which `getNormalizedOX()` and `getNormalizedOY()` return `0`. |
| **`AXIS_MIDPOINT`** | `500.f` | Center reference value used when normalizing axis readings. |
| **`MAX_AXIS`** | `1023.f` | Maximum raw analog axis value. |

### Types

The `Joystick` struct stores two analog pins (`"vrx"` and `"vry"`) in a `Map<Pin>` and a `Pushbutton swBtn` for the click switch. Initialize it with `Joystick(_pinOX, _pinOY, _pinSw)` or default-construct it and call `attach(_pinOX, _pinOY, _pinSw)` in `setup()`.

#### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _pinOX`, `uint8_t _pinOY`, `uint8_t _pinSw` | `void` | Attaches the X and Y analog pins and initializes the switch `Pushbutton`. |
| `getOX()` | N/A | `int` | Returns the raw analog reading from the X axis pin. |
| `getOY()` | N/A | `int` | Returns the inverted raw analog reading from the Y axis pin. |
| `getNormalizedOX()` | N/A | `float` | Returns the normalized X axis value in `[-1, 1]`, clamping to `0` within `DEADZONE`. |
| `getNormalizedOY()` | N/A | `float` | Returns the normalized Y axis value in `[-1, 1]`, clamping to `0` within `DEADZONE`. |
| `getVectorAngle()` | `bool useDeg` | `float` | Computes the stick vector angle across the full circle in radians (`false` by default) or degrees (`true`), returning `0` when centered. |
| `getSwitch()` | N/A | `int` | Updates `swBtn` and returns its current state. |

---

## Photoresistor

| Sensor Information | _`Photoresistor`_ |
|:-:|:-:|
| **Filename** | `photoresistor.h` |
| **Includes** | `Arduino.h`, `pin.h` |
| **Prerequisites** | None |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>0</td></tr> <tr><td>OUTPUT</td><td>1</td></tr></table> |

![Photoresistor diagram](/assets/sensors/Photoresistor_diag.png)

> 📋 **Note**
>
> The `DO` pin in the image with not connection to the board is the Digital Output. Our implementation, however, does not take it into account and is thought with only the Analog Output in mind.

> 📋 **Note**
>
> `MIN_PHOT` and `MAX_PHOT` depend on physical lighting conditions. In `attach()`, `m_pin` is currently initialized with `Pin(_pin, OUTPUT)` before calling `analogRead()`.

### Constants

| Name | Value | Description |
|:-|:-:|:-|
| **`MIN_PHOT`** | `5.f` | Default minimum raw photoresistor reading. |
| **`MAX_PHOT`** | `65.f` | Default maximum raw photoresistor reading. |

### Types

The `Photoresistor` struct stores `Pin m_pin` along with calibration bounds `m_min` and `m_max`. Create one via `Photoresistor(_pin, _photoMin = MIN_PHOT, _photoMax = MAX_PHOT)` or default-construct and call `attach(_pin, _photoMin, _photoMax)` in `setup()`.

#### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _pin`, `int _photoMin`, `int _photoMax` | `void` | Configures the pin and sets the calibration range (`m_min`, `m_max`). |
| `readRaw()` | N/A | `int` | Returns the raw `analogRead()` value from the pin. |
| `readRange()` | `int _rangeMin`, `int _rangeMax` | `int` | Maps the raw reading from `[m_min, m_max]` to `[_rangeMin, _rangeMax]` (`0` to `100` by default). |
| `readThreshold()` | `int _threshold`, `int _hysteresis` | `int` | Uses the raw reading against activation `_threshold` with optional hysteresis applied to check deactivation. Returns whether to remain static (`0`), activate (`1`) and deactivate (`-1`). |

---

## Potentiometer

| Sensor Information | _`Potentiometer`_ |
|:-:|:-:|
| **Filename** | `potentiometer.h` |
| **Includes** | `Arduino.h`, `pin.h` |
| **Prerequisites** | Optional macros before including `potentiometer.h`: `MAX_VOLTAGE` (defined in main), `MAX_COLOR` (from `rgb.h`), or `MIN_BUZZ` and `MAX_BUZZ` (from `buzzer.h`). |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>1</td></tr> <tr><td>OUTPUT</td><td>0</td></tr></table> |

![Potentiometer diagram](/assets/sensors/Potentiometer_diag.png)

> 📋 **Note**
>
> There are alternative pin distributions.
> ![Potentiometer alternative pin distribution](/assets/sensors/Potentiometer_alt.png)

### Constants

| Name | Value | Description |
|:-|:-:|:-|
| **`MAX_POTMTR`** | `1023.f` | Maximum analog reading scale for the potentiometer. |
| **`POT2VOLTAGE`** | `MAX_VOLTAGE/MAX_POTMTR` | Defined when `MAX_VOLTAGE` is defined; converts raw readings to voltage scale. |
| **`POT2CLR`** | `MAX_COLOR/MAX_POTMTR` | Defined when `MAX_COLOR` is defined; converts raw readings to color scale. |
| **`POT2BUZZ`** | `(MAX_BUZZ - MIN_BUZZ)/MAX_POTMTR` | Defined when both `MAX_BUZZ` and `MIN_BUZZ` are defined; converts raw readings to buzzer scale. |

### Types

The `Potentiometer` struct wraps an `INPUT` pin (`Pin m_pin`). Instantiate it with `Potentiometer(_pin)` or default-construct it and call `attach(_pin)` in `setup()`.

#### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _pin` | `void` | Configures the given pin as `INPUT`. |
| `readRaw()` | N/A | `int` | Returns the raw `analogRead()` value from the pin. |
| `readVoltage()` | N/A | `int` | Available when `MAX_VOLTAGE` is defined; returns `readRaw() * POT2VOLTAGE`. |
| `readColor()` | N/A | `int` | Available when `MAX_COLOR` is defined; returns `readRaw() * POT2CLR`. |
| `readBuzzer()` | N/A | `int` | Available when `MAX_BUZZ` and `MIN_BUZZ` are defined; returns `readRaw() * POT2BUZZ`. |

---

## Pushbutton

| Sensor Information | _`Pushbutton`_ |
|:-:|:-:|
| **Filename** | `pushbutton.h` |
| **Includes** | `Arduino.h`, `pin.h` |
| **Prerequisites** | None |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>1 (`INPUT_PULLUP`)</td></tr> <tr><td>OUTPUT</td><td>0</td></tr></table> |

![Pushbutton diagram](/assets/sensors/Pushbutton_diag.png)

> 📋 **Note**
>
> There are alternative pin distributions.

### Types

The `Pushbutton` struct tracks `Pin m_pin` along with `curr_press` and `prev_press` state booleans. Construct it with `Pushbutton(_pin)` or default-construct it and call `attach(_pin)` in `setup()`.

#### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _pin` | `void` | Sets the pin mode to `INPUT_PULLUP`. |
| `update()` | N/A | `void` | Shifts `curr_press` into `prev_press` and reads the new pin state via `digitalRead()`. |
| `getPrevious()` | N/A | `bool` | Returns the previous button state (`prev_press`). |
| `getCurrent()` | N/A | `bool` | Returns the current button state (`curr_press`). |
| `pressed()` | N/A | `bool` | Returns `true` on a rising transition (`!prev_press && curr_press`). |
| `released()` | N/A | `bool` | Returns `true` on a falling transition (`prev_press && !curr_press`). |
| `held()` | N/A | `bool` | Returns `true` when both `prev_press` and `curr_press` are `true`. |

---

## Tilt Switch

| Sensor Information | _`TiltSw`_ |
|:-:|:-:|
| **Filename** | `tilt_switch.h` |
| **Includes** | `Arduino.h`, `pin.h` |
| **Prerequisites** | None |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>1 (`INPUT_PULLUP`)</td></tr> <tr><td>OUTPUT</td><td>0</td></tr></table> |

![Tilt switch diagram](/assets/sensors/Tilt_diag.png)

> 📋 **Note**
>
> Since the pin uses `INPUT_PULLUP`, `digitalRead()` returns `HIGH` while the switch is open and `LOW` while it is closed. Ball tilt switches close their contacts when upright, so depending on how the switch is mounted, `isUpright()` may return `false` while the sensor is actually upright.

### Types

The `TiltSw` struct tracks `Pin m_pin` along with `m_isUpright` and `m_prev` state booleans (also we have `m_lastReading`, `m_lastDebounceTime` and `m_debounceDelay` for debouncing). Construct it with `TiltSw(_pin, _delay)` or default-construct it and call `attach(_pin, _delay)` in `setup()`.

#### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _pin`, `uint32_t _delay` | `void` | Sets the pin mode to `INPUT_PULLUP` and the debounce delay. |
| `update()` | N/A | `void` | Shifts `m_isUpright` into `m_prev` and reads the new pin state via `digitalRead()`. |
| `isUpright()` | N/A | `bool` | Returns the current switch state (`m_isUpright`). |
| `changed()` | N/A | `bool` | Returns `true` when the current state differs from the previous one (`m_prev != m_isUpright`). |

---

## Servomotor

![Servomotor diagram](/assets/sensors/Servo_diag.png)

### Servo 180

| Sensor Information | _`Servo180`_ |
|:-:|:-:|
| **Filename** | `servo_180.h` |
| **Includes** | `Arduino.h`, `Servo.h` |
| **Prerequisites** | `Servo.h` library |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>0</td></tr> <tr><td>OUTPUT</td><td>1 (PWM)</td></tr></table> |

> 📋 **Note**
>
> `MAX_ANGLE` can be lower (around `160`–`170`) or higher (around `270`) depending on the servo manufacturer. The `float` overloads for the constructor, `attach()`, and `move()` expect angles in radians and convert them to degrees using `RAD_TO_DEG`.

#### Constants

| Name | Value | Description |
|:-|:-:|:-|
| **`MAX_ANGLE`** | `180` | Maximum target angle boundary used to clamp `move()` values between `0` and `MAX_ANGLE`. |

#### Types

The `Servo180` struct wraps a `Servo m_motor` instance and stores the initial position (`uint8_t m_ini_pos = 0`). It can be constructed with `Servo180(_pin, _iniAngle)` (accepting either `uint8_t` degrees or `float` radians) or default-constructed and initialized via `attach(_pin, _ini = 0)` in `setup()`. Its destructor automatically calls `m_motor.detach()`.

##### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _pin`, `uint8_t _ini` | `void` | Attaches the servo pin, saves `_ini` (`0` by default) as `m_ini_pos`, and moves to that initial angle. |
| `setInitialPosAgl()` | `uint8_t _ini` | `void` | Saves `_ini` as the initial angle. |
| `setInitialPosRad()` | `float _ini` | `void` | Converts `_ini` from radians to degrees, and sets it as the initial angle. |
| `moveAgl()` | `uint8_t _angle` | `void` | Clamps `_angle` between `0` and `MAX_ANGLE` and writes the position to the servo. |
| `moveRad()` | `float _rad` | `void` | Converts `_rad` from radians to degrees and moves the servo. |
| `resetPos()` | N/A | `void` | Moves the servo back to its stored initial angle (`m_ini_pos`). |

---

### Servo 360

| Sensor Information | _`Servo360`_ |
|:-:|:-:|
| **Filename** | `servo_360.h` |
| **Includes** |  `Arduino.h`, `Servo.h` |
| **Prerequisites** | `Servo.h` library |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>0</td></tr> <tr><td>OUTPUT</td><td>1 (PWM)</td></tr></table> |

> 📋 **Note**
>
> `Servo360` controls a continuous rotation servo using both standard degree offsets around `STOP_VAL` and microsecond pulse offsets around `STOP_MICRO_VAL`. `MAX_MICRO_SPEED` is set to `500` by default (covering `[1000, 1500, 2000]` microseconds), though it can be higher for manufacturers that use `[700, 1500, 2300]`. Note that in `setMotorSpd()`, `_spd / MAX_SPEED` performs integer division since `MAX_SPEED` is `90` before casting to `float`.

#### Constants

| Name | Value | Description |
|:-|:-:|:-|
| **`STOP_VAL`** | `90` | Neutral stop value passed to `m_motor.write()` to halt rotation. |
| **`MAX_SPEED`** | `90` | Maximum speed offset from `STOP_VAL` used to clamp `_spd` in `setMotorSpd()`. |
| **`STOP_MICRO_VAL`** | `1500` | Neutral microsecond pulse width passed to `m_motor.writeMicroseconds()` to halt rotation. |
| **`MAX_MICRO_SPEED`** | `500` | Maximum microsecond speed offset from `STOP_MICRO_VAL` (can be higher depending on manufacturer pulse ranges). |

#### Types

The `Servo360` struct manages a `Servo m_motor`, a standard speed offset (`uint8_t m_speed = 80`), and a microsecond speed offset (`uint16_t m_micro_speed = 0`). Initialize it via `Servo360(_pin, _spd)` or default-construct it and call `attach(_pin, _spd)` in `setup()`. Its destructor automatically detaches the motor.

##### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _pin`, `uint8_t _spd` | `void` | Attaches the servo pin and configures the initial speed via `setMotorSpd(_spd)`. |
| `stop()` | N/A | `void` | Stops the continuous servo by writing `STOP_VAL`. |
| `rotate()` | N/A | `void` | Rotates the servo in one direction using `STOP_VAL - m_speed`. |
| `rotateOpposite()` | N/A | `void` | Rotates the servo in the opposite direction using `STOP_VAL + m_speed`. |
| `rotateClckws()` | N/A | `void` | Rotates the servo clockwise using `STOP_MICRO_VAL - m_micro_speed` microseconds. |
| `rotateCtrClckws()` | N/A | `void` | Rotates the servo counter-clockwise using `STOP_MICRO_VAL + m_micro_speed` microseconds. |
| `getCurrSpd()` | N/A | `uint16_t` | Returns the last value written to the servo via `m_motor.read()`. |
| `overrideCurrSpd()` | `uint8_t _spd` | `void` | Directly writes a raw value `_spd` to the servo via `m_motor.write()`. |
| `overrideCurrSpdMc()` | `uint16_t _spd` | `void` | Directly writes a raw microsecond pulse `_spd` via `m_motor.writeMicroseconds()`. |
| `setMotorSpd()` | `uint8_t _spd` | `void` | Clamps `_spd` between `0` and `MAX_SPEED` and updates both `m_speed` and `m_micro_speed`. |

---

## DC Motor

| Sensor Information | _`MotorDC`_ |
|:-:|:-:|
| **Filename** | `dc_motor.h` |
| **Includes** | `Arduino.h`, `pin.h`, `hashmap.h` |
| **Prerequisites** | L293D motor controller and a power supply module |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>0</td></tr> <tr><td>OUTPUT</td><td>3 (1 PWM for speed)</td></tr></table> |

![DC motor diagram](/assets/sensors/DCMotor_diag.png)

> 📋 **Note**
>
> Expected wiring for the L293D controller chip:
>  - Pin 1 (Enable 1,2) goes to the speed pin (`_spdPin`, PWM)
>  - Pin 2 (Input 1) goes to the counter-clockwise pin (`_ctrClkwsPin`)
>  - Pin 7 (Input 2) goes to the clockwise pin (`_clkwsPin`)
>  - Pins 3 and 6 (Output 1 and 2) go to the motor
>  - Pin 4 goes to the ground of the power supply module
>  - Pin 8 goes to the voltage of the power supply module
>
> The chip also needs its logic supply (pin 16) connected to 5V. Pins 5, 12 and 13 are additional grounds.

> 📋 **Note**
>
> `getSpeed()` calls `analogRead()` on the speed pin, which is a PWM output, so it does not return the value written with `analogWrite()`. On boards such as the Uno, `analogRead()` interprets the number as an analog channel (`analogRead(5)` reads `A5`), and the 10 bit result (`0` to `1023`) is truncated into a `uint8_t`. Because of this, `isSpinning()` and the start up push check inside `setSpeed()` are not reliable. Also, `(uint8_t)(0-1)` wraps around to `255`, and any non-zero `_spd` below `MIN_DC_SPEED` is raised to `MIN_DC_SPEED`.

### Constants

| Name | Value | Description |
|:-|:-:|:-|
| **`MIN_DC_SPEED`** | `92` | Minimum PWM value written by `setSpeed()` and threshold used by `isSpinning()`. Can change depending on motor and manufacturer. |

### Types

The `MotorDC` struct stores its three pins in a `Map<Pin>` under `"speed"`, `"clkws"`, and `"ctrClkws"`. Initialize it with `MotorDC(_spdPin, _ctrClkwsPin, _clkwsPin)` or default-construct it and call `attach(_spdPin, _ctrClkwsPin, _clkwsPin)` in `setup()`. Note that the counter-clockwise pin comes before the clockwise pin in both.

#### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `attach()` | `uint8_t _spdPin`, `uint8_t _ctrClkwsPin`, `uint8_t _clkwsPin` | `void` | Stores the speed, counter-clockwise, and clockwise pins in the pin map. |
| `setDirection()` | `bool _clockwise` | `void` | Writes `HIGH` to one direction pin and `LOW` to the other, spinning clockwise when `true` and counter-clockwise when `false`. |
| `getSpeed()` | N/A | `uint8_t` | Returns the `analogRead()` value of the speed pin, cast to `uint8_t`. |
| `isSpinning()` | N/A | `bool` | Returns `true` when `getSpeed()` is above `MIN_DC_SPEED`. |
| `setSpeed()` | `uint8_t _spd` | `void` | Stops the motor when `_spd` is `0`. Otherwise, gives a 25 ms start up push at full duty (`255`) if `getSpeed()` is at or below `MIN_DC_SPEED`, then writes `max(MIN_DC_SPEED, _spd)`. |

---

## Stepper Motor

| Sensor Information | _`Stepper`_ |
|:-:|:-:|
| **Filename** | `stepper_motor.h` |
| **Includes** | `Arduino.h`, `Stepper.h` |
| **Prerequisites** | `Stepper.h` library and ULN2003 driver |
| **Required Pin(s)** | <table><tr><td>**Type**</td><td>**Amount**</td></tr><tr><td>INPUT</td><td>0</td></tr> <tr><td>OUTPUT</td><td>4</td></tr></table> |

![Stepper motor diagram](/assets/sensors/stepper_diag.png)

> 📋 **Note**
>
> The coil sequence needed for smooth rotation with the ULN2003 driver is `in1 -> in3 -> in2 -> in4` rather than `in1 -> in2 -> in3 -> in4`, so `initStepper()` swaps `_in2` and `_in3` when building the `Stepper`.

> 📋 **Note**
>
> The driver is usually paired with a 28BYJ-48 motor, which is commonly used with `2048` steps per revolution in the official `Stepper.h` library.

> 📋 **Note**
>
> When `_spd` is `0`, the speed is not set, so `setSpeed()` must be called on the returned `Stepper` before calling `step()`.

### Types

There is no custom type within this file. Instead, it provides the `initStepper()` helper, which builds and returns a `Stepper` from the `Stepper.h` library with the coil pins reordered for the ULN2003 driver.

#### Functions

| Function | Arguments | Returns | Description |
|:-|:-:|:-:|:-|
| `initStepper()` | `int _steps`, `uint8_t _in1`, `uint8_t _in2`, `uint8_t _in3`, `uint8_t _in4`, `uint32_t _spd` | `Stepper` | Creates a `Stepper` with `_steps` steps per revolution on the reordered pins, setting its speed in RPM when `_spd` is greater than `0` (`0` by default). |