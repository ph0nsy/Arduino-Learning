# Projects

## Base Project

| Info | _`Project`_ |
|:-:|:-:|
| **File** | `project.h` |
| **Includes** | None |
| **Pins** | None |

### Overview

The `Project` struct is the base interface that all projects inherit from. It defines a default constructor and two virtual lifecycle methods (`SetUp()` and `Loop()`) that derived structs override, along with the shared `DELAY` constant (`500` ms).

### Details

* **Constants:** `DELAY` (`500` ms default delay)
* **Members & State:** None (virtual interface only)
* **Functions:** `SetUp()` (initializes hardware and pins), `Loop()` (runs recurring project logic)

---

## Joystick-Controlled Servo

| Info | _`JoystickServo_Project`_ |
|:-:|:-:|
| **File** | `joystick_controlled_servo.h` |
| **Includes** | `projects/project.h`, `sensors/joystick.h`, `sensors/servo_180.h` |
| **Pins** | **INPUT:** 3 (`A0`, `A1`, `2U`) - **OUTPUT:** 1 (`8U`) |

### Overview

`JoystickServo_Project` maps a `Joystick` to a standard `Servo` motor around a neutral center value. Deflections along the X and Y axes shift the output position relative to `pos[1]` (`90`).

### Details

* **Variables:** `int pos[3] = { 60, 90, 120 }`, `Joystick js`, `Servo180 motor`
* **Functions:**
  * `SetUp()`: Sets up `js` on pins `A0`, `A1`, and `2U`, and attaches `motor` to pin `8U`
  * `Loop()`: Computes X and Y offsets from `getNormalizedOX()` and `getNormalizedOY()` against `pos` and writes the result to `motor`

---

## LED Counter

| Info | _`CounterLED_Project`_ |
|:-:|:-:|
| **File** | `led_counter.h` |
| **Includes** | `projects/project.h`, `sensors/led.h` |
| **Pins** | **INPUT:** 0 - **OUTPUT:** 4 (`11U`, `10U`, `9U`, `8U`) |

![Bitcounter board](/assets/projects/Bitcounter_cir.png)

### Overview

`CounterLED_Project` displays an incrementing binary count across four `LED`s. Each bit of `count` drives one LED digitally, wrapping back to `0` once it reaches 2^LED_COUNT (`16`).

### Details

* **Constants:** `LED_COUNT` (`4`), `DELAY_NEXT` (`2000` ms between steps)
* **Variables:** `int count = 0`, `uint8_t ledPins[LED_COUNT] = { 11U, 10U, 9U, 8U }`, `LED leds[LED_COUNT]`
* **Functions:**
  * `SetUp()`: Initializes each `LED` in `leds` using `ledPins`
  * `Loop()`: Increments and wraps `count`, sets each LED state using bitwise masking (`count & (1 << i)`), and waits `DELAY_NEXT` ms

---

## Photoresistor-Controlled Buzzer

| Info | _`PhotoresistorBuzzer_Project`_ |
|:-:|:-:|
| **File** | `photoresistor_controlled_buzzer.h` |
| **Includes** | `projects/project.h`, `sensors/buzzer.h`, `sensors/photoresistor.h` |
| **Pins** | **INPUT:** 0 (`A0` set as `OUTPUT` by `Photoresistor`) - **OUTPUT:** 2 (`A0`, `8U`) |

> 📋 **Note**
>
> Output behavior depends on physical lighting conditions and how `Photoresistor` calibrates raw light readings.

### Overview

`PhotoresistorBuzzer_Project` varies a `Buzzer`'s pulse downtime based on light levels read by a `Photoresistor`. Brighter or darker ambient light changes the mapped delay in `[100, 1000]` and triggers `buzzActive()`.

### Details

* **Variables:** `Buzzer buzz`, `Photoresistor photo`
* **Functions:**
  * `SetUp()`: Attaches `photo` to `A0` and `buzz` to `8U`
  * `Loop()`: Maps `photo.read(100, 1000)` to the buzzer downtime and calls `buzzActive()`

---

## Photoresistor-Controlled Servomotor

| Info | _`PhotoresistorServomotor_Project`_ |
|:-:|:-:|
| **File** | `photoresistor_servomotor_con.h` |
| **Includes** | `projects/project.h`, `sensors/photoresistor.h`, `sensors/servo_180.h` |
| **Pins** | **INPUT:** 0 (`A2` set as `OUTPUT` by `Photoresistor`) - **OUTPUT:** 2 (`A2`, `9U`) |

> 📋 **Note**
>
> Assumes raw light readings roughly span `[0, 65]` (scaling `readRaw()` by `32.5f`) and prints `processPhoto`, `diff`, `result`, and `pulseIdx` over `Serial`.

### Overview

`PhotoresistorServomotor_Project` moves a `Servo180` across a set of target angles (`positions`) as lighting changes. It indexes and interpolates between entries in `positions` based on the scaled photoresistor reading.

### Details

* **Variables:** `uint8_t positions[3] = {90, 70, 50}`, `Photoresistor photo`, `Servo180 motor`
* **Functions:**
  * `SetUp()`: Initializes `photo` on `A2` and `motor` on `9U` with an initial angle of `70U`
  * `Loop()`: Scales `readRaw()`, interpolates across `positions` with boundary safeguards, sends `result` via `moveAgl(result)`, and logs values to `Serial`

---

## Potentiometer-Controlled Buzzer

| Info | _`PotentiometerBuzzer_Project`_ |
|:-:|:-:|
| **File** | `potentiometer_controlled_buzzer.h` |
| **Includes** | `projects/project.h`, `sensors/buzzer.h`, `sensors/potentiometer.h` |
| **Pins** | **INPUT:** 1 (`A0`) - **OUTPUT:** 1 (`8U`) |

> 📋 **Note**
>
> `buzzer.h` must be included before `potentiometer.h` so `MIN_BUZZ` and `MAX_BUZZ` are available to enable `readBuzzer()`.

### Overview

`PotentiometerBuzzer_Project` adjusts a `Buzzer`'s pulse downtime using a `Potentiometer`. Turning the potentiometer shifts the delay by `potm.readBuzzer() + MIN_BUZZ` on each iteration.

### Details

* **Variables:** `Buzzer buzz`, `Potentiometer potm`
* **Functions:**
  * `SetUp()`: Initializes `buzz` on `8U` and `potm` on `A0`
  * `Loop()`: Computes `potm.readBuzzer() + MIN_BUZZ`, updates `buzz`'s downtime, and runs `buzzActive()`

---

## Potentiometer-Controlled LED

| Info | _`PotentiometerLED_Project`_ |
|:-:|:-:|
| **File** | `potentiometer_controlled_led.h` |
| **Includes** | `projects/project.h`, `rgb.h`, `sensors/led.h`, `sensors/potentiometer.h` |
| **Pins** | **INPUT:** 1 (`A2`) - **OUTPUT:** 1 (`6U`) |

![Front potentiometer-LED board](/assets/projects/Potentiometer_LED_cir_01.png)
![Back potentiometer-LED board](/assets/projects/Potentiometer_LED_cir_02.jpg)

> 📋 **Note**
>
> `rgb.h` must be included before `potentiometer.h` so `MAX_COLOR` is defined and `readColor()` is available.

### Overview

`PotentiometerLED_Project` controls the PWM brightness of a single `LED` using a `Potentiometer`. It reads a color-scaled value from the potentiometer and applies it every `DELAY` ms.

### Details

* **Variables:** `LED led`, `Potentiometer potm`
* **Functions:**
  * `SetUp()`: Initializes `led` on `6U` and `potm` on `A2`
  * `Loop()`: Sets analog LED output using `potm.readColor()` and delays for `DELAY` ms

---

## Pushbutton-Controlled LED

| Info | _`PushbuttonLED_Project`_ |
|:-:|:-:|
| **File** | `pushbutton_controlled_led.h` |
| **Includes** | `projects/project.h`, `sensors/led.h`, `sensors/pushbutton.h` |
| **Pins** | **INPUT:** 1 (`12U`) - **OUTPUT:** 1 (`8U`) |

### Overview

`PushbuttonLED_Project` toggles an `LED` on and off when a `Pushbutton` is released. It polls button state transitions continuously in `Loop()`.

### Details

* **Variables:** `Pushbutton btn`, `LED led`
* **Functions:**
  * `SetUp()`: Initializes `btn` on `12U` and `led` on `8U`
  * `Loop()`: Calls `btn.update()` and toggles `led` whenever `btn.released()` returns `true`

---

## Pushbuttons Dimmable LED

| Info | _`Pushbuttons_LR_LED_Project`_ |
|:-:|:-:|
| **File** | `pushbuttons_dimmable_led.h` |
| **Includes** | `projects/project.h`, `sensors/led.h`, `sensors/buzzer.h`, `sensors/pushbutton.h` |
| **Pins** | **INPUT:** 2 (`13U`, `12U`) - **OUTPUT:** 2 (`11U`, `8U`) |

> 📋 **Note**
>
> `led.shrink()` and `led.grow()` update `m_state` internally without calling `analogWrite()`, and `buzz` triggers when the LED state is at `0` or `MAX_ANALOG` across the check.

### Overview

`Pushbuttons_LR_LED_Project` uses two pushbuttons to step an `LED` down or up while sounding a `Buzzer` at the endpoints. Holding the left or right button shrinks or grows the LED state every `50` ms.

### Details

* **Variables:** `Pushbutton btn_l`, `Pushbutton btn_r`, `LED led`, `Buzzer buzz`
* **Functions:**
  * `SetUp()`: Initializes `btn_l` (`13U`), `btn_r` (`12U`), `led` (`11U`), and `buzz` (`8U`)
  * `Loop()`: Updates both buttons, adjusts `led` via `shrink()` or `grow()` if held, buzzes at `0` or `MAX_ANALOG` boundaries, and delays `50` ms

---

## RGB LED

| Info | _`RGB_LED_Project`_ |
|:-:|:-:|
| **File** | `rgb_led.h` |
| **Includes** | `projects/project.h`, `sensors/led_rgb.h` |
| **Pins** | **INPUT:** 0 - **OUTPUT:** 3 (`A0`, `A1`, `A2`) |

> 📋 **Note**
>
> Requires an active `Serial` connection; `Loop()` waits for `Serial.available()` and parses integer values (`Serial.parseInt()`) sequentially for `"r"`, `"g"`, and `"b"`.

### Overview

`RGB_LED_Project` sets the red, green, and blue channels of an `LED_RGB` from values typed over `Serial`. After each channel is updated, it echoes the stored channel value back to the serial monitor.

### Details

* **Variables:** `String msg[3] = {"R: "," - G: "," - B: "}`, `LED_RGB led`
* **Functions:**
  * `SetUp()`: Initializes `led` on pins `A0`, `A1`, and `A2` with a default `RGB()` color
  * `Loop()`: Prompts for and reads red, green, and blue integers from `Serial`, sets each channel on `led`, and prints the resulting values