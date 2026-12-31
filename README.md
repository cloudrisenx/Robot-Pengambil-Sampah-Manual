<div align="center">
  <h1>Trash Picker Robot (Manual)</h1>
  <p><strong>Arduino Mega firmware for a four-wheel robot that picks up trash baskets, driven with a PS2 gamepad.</strong></p>
  <p>The robot moves in any direction, turns on the spot, raises and lowers an arm, and moves two servos.</p>

  <p>
    <img src="https://img.shields.io/badge/board-Arduino%20Mega%202560-00878F?style=flat-square&logo=arduino&logoColor=white" alt="Board: Arduino Mega 2560">
    <img src="https://img.shields.io/badge/built%20with-C%2B%2B-333?style=flat-square&logo=cplusplus&logoColor=white" alt="Built with C++">
    <a href="https://github.com/cloudrisenx/Robot-Pengambil-Sampah-Manual/actions/workflows/build.yml"><img src="https://github.com/cloudrisenx/Robot-Pengambil-Sampah-Manual/actions/workflows/build.yml/badge.svg" alt="Build status"></a>
  </p>

  <p>
    <a href="#how-it-works">How it works</a> ·
    <a href="#controls">Controls</a> ·
    <a href="#wiring">Wiring</a> ·
    <a href="#installation">Installation</a> ·
    <a href="#troubleshooting">Troubleshooting</a> ·
    <a href="#credits">Credits</a>
  </p>
</div>

> [!IMPORTANT]
> This repository documents a learning project from early 2024. The robot was **built and tested at that time**, and the main work left was tuning the PID values. A few small safety and build fixes were added in December 2026 and have only been compiled, so lift the wheels off the ground the first time you upload this version.

"Manual" means a person drives it. There is no autonomous mode.

## How it works

```mermaid
flowchart LR
    pad[PS2 gamepad] --> mega[Arduino Mega 2560]
    mega --> mix[Wheel speed mixing]
    mix --> wheels[4 wheel motors]
    mega --> arm[Arm motor, up and down]
    mega --> servo[Servos]
```

Up to 20 times a second, the sketch reads the gamepad, turns the requested direction into a speed for each wheel, and updates the arm and servos.

The wheel math expects wheels that push at 45 degrees to the body, so the robot can go sideways without turning. For sideways speed `x`, forward and back speed `y` (negative is forward) and turn speed `w`:

| Wheel | Speed |
| --- | --- |
| Rear right | `(-x - y) / √2 + w` |
| Front right | `(x + y) / √2 + w` |
| Rear left | `(x - y) / √2 + w` |
| Front left | `(-x + y) / √2 + w` |

Each result is limited to the PWM range, 0 to 255, and its sign sets the direction.

**If the gamepad receiver stops answering, the wheels and arm stop.** They can move again when it answers.

## Controls

| Input | Action |
| --- | --- |
| Left stick | Drive in any direction, with variable speed |
| D-pad | Drive forward, back, left or right at a fixed, higher speed |
| L1 / R1 | Turn on the spot, in opposite directions |
| Right stick, up and down | Move the arm motor. It is on or off, with no speed control |
| R2 / L2 (hold) | Raise or lower the angle of servo 1, between 0 and 130 degrees |
| Square / Cross | Move servo 2 to 30 / 0 degrees |

Servos 1 and 2 go to 0 degrees when the gamepad first answers, so keep hands clear at power-on.

## Wiring

Pin numbers are for the Arduino Mega 2560 and are set in [`Main/Main.ino`](Main/Main.ino).

**Motors.** Each motor takes two control signals, one per direction.

| Motor | Name in code | Pin 1 | Pin 2 |
| --- | --- | --- | --- |
| Front left | A | 4 | 13 |
| Rear left | B | 9 | 11 |
| Front right | C | 5 | 7 |
| Rear right | D | 3 | 2 |
| Arm | F | 31 | 12 |

The sketch also holds pin 29 high, as the motor drivers' enable signal.

**PS2 receiver**

| Signal | Pin |
| --- | --- |
| Data | 51 |
| Command | 50 |
| Attention (select) | 53 |
| Clock | 52 |

**Servos**

| Servo | Pin | Position |
| --- | --- | --- |
| 1 | 6 | Front |
| 2 | 8 | Middle |
| 3 | 10 | Bottom. Attached, but no button moves it |

The motor driver model and power supply were not recorded. Power the motors and servos from their own supply, not from the Mega's 5 V pin, and connect all grounds together.

## Installation

### PlatformIO

[PlatformIO](https://platformio.org/install) downloads the libraries for you. Connect the Mega by USB, then run:

```bash
git clone https://github.com/cloudrisenx/Robot-Pengambil-Sampah-Manual.git
cd Robot-Pengambil-Sampah-Manual
pio run --target upload
```

### Arduino IDE

1. Install the **Servo** library from the Library Manager.
2. Download [Arduino-PS2X](https://github.com/madsci1016/Arduino-PS2X) and copy its `PS2X_lib` folder into your Arduino `libraries` folder.
3. Open `Main/Main.ino`, choose **Arduino Mega or Mega 2560**, and upload.

## Troubleshooting

Open the serial monitor at **115200** baud. While the gamepad works, it prints the angle of servo 1.

| What you see | What to check |
| --- | --- |
| `Gamepad error: 1` | No gamepad found. Check the receiver's wiring and power |
| `Gamepad error: 2` | Gamepad found, but it does not accept commands |
| Nothing moves and no angle is printed | The gamepad is not answering. Turn it on and pair it with the receiver |
| A wheel turns the wrong way | Swap that motor's two pins in `Main.ino` |
| The arm moves by itself | The stick does not center well. Raise `ARM_DEADZONE` |

## Project structure

| File | Contents |
| --- | --- |
| [`Main/Main.ino`](Main/Main.ino) | Pins, gamepad input, wheel math and motor output |
| [`Main/PID.h`](Main/PID.h) | A PID controller for wheel speed. Not active yet: the P, I and D values are still 0 and need tuning, and it needs wheel encoders |
| [`Main/_BOT1.h`](Main/_BOT1.h) | Gripper servo angles from an earlier version. Not in use |
| [`platformio.ini`](platformio.ini) | Build settings and libraries |

Comments in the code are in Indonesian.

## Credits

- **[Daya Sjahpoetro](https://github.com/anno2003)** (622022003), team leader, who wrote the original code and taught me how it works while I worked on this robot.
- [Arduino-PS2X](https://github.com/madsci1016/Arduino-PS2X) by Bill Porter, for reading the gamepad.

## License

No license has been chosen yet.
