# Smart Home Control and Monitoring System (PIC18F6722)

A real-time, modular embedded automation and security system built around the Microchip PIC18F6722 microcontroller (8 MHz) and verified in Proteus 8 Professional. The firmware is written in C using Visual Studio Code and compiled with MPLAB XC8.

## Overview

The system integrates closed-loop environmental monitoring, dual-mode (Automatic/Manual) appliance control, an interactive password-protected door access mechanism, dual visual telemetry (16x2 LCD and multiplexed 2-digit 7-Segment display), and a fail-safe hardware Emergency Stop override.

To ensure deterministic real-time execution in Proteus 8 without CPU overload, all floating-point arithmetic (`float`, `snprintf`) is replaced with fixed-point integer math (`temp_x10`), LCD updates use change-detection string caching, and all periodic tasks are scheduled exclusively through a single 10 ms Timer0 overflow interrupt.

## Key Features

- **Automated Temperature Control (LM35 + ADC + PWM):**
  - Samples ambient temperature on `AN0` (10-bit ADC) in fixed-point tenths of a degree.
  - Above `30.0 C`: activates the cooling fan relay and scales `CCP1` PWM duty cycle (`30%` to `100%`).
  - At or above `40.0 C`: activates the red over-temperature alert LED.
  - Below `20.0 C`: activates the heater relay and turns off the fan.
  - Between `20.0 C` and `30.0 C`: safe zone (both fan and heater OFF).
- **Smart Lighting Control (LDR + PWM):**
  - Monitors ambient light on `RA1` and automatically drives the lamp relay with `80%` `CCP2` PWM duty cycle when light drops below `30%`.
- **Dual-Mode Appliance Control:**
  - Seamless switching between Automatic (`A`) and Manual (`M`) modes via the 4x4 keypad.
  - Relay coils are isolated via NPN `2N2222` transistors and protected with `1N4007` flyback diodes.
- **Interactive Door Security:**
  - 4-digit password entry (default: `1234`) with masked LCD feedback (`****`).
  - Valid entry unlocks the door servo (`RD6`, 2 ms pulse), turns on the green LED, and auto-relocks after 3 seconds.
  - Three consecutive invalid attempts trigger a 5-second lockout with buzzer, red LED, and live countdown on the LCD.
- **Selectable Dual Display:**
  - 16x2 LCD (4-bit mode) displaying temperature, light percentage, operating mode, and appliance states.
  - Multiplexed 2-digit Common Cathode 7-Segment display cycling between Temperature (`C`), Light Level (`%`), and Device Status Code (`10` = Fan, `20` = Heater, `01` = Lamp).
- **Timer0-Only Interrupt Architecture:**
  - Single 10 ms Timer0 overflow ISR drives 7-Segment multiplexing and asserts `volatile` software flags for keypad scanning (`50 ms`), sensor/UI updates (`200 ms`), and security timers (`1 s`).
- **Hardware Emergency Stop (`E_STOP`):**
  - Highest-priority active-low input on `RA2` that immediately de-energizes all relays and PWM outputs, resets the 7-Segment display to `00`, and activates audible/visual alarms.

## Repository Structure

```text
.
├── main.c              # Configuration bits, initialization sequence, ASCII formatter, and super-loop
├── timer.h / timer.c   # Timer0 10 ms ISR and volatile software timing flags
├── devices.h / .c      # GPIO setup, Timer2/CCP1/CCP2 PWM (~500 Hz), relays, alarms, E-STOP, status code
├── temperature.h / .c  # 10-bit ADC (AN0), fixed-point LM35 conversion, thermal auto-control
├── light.h / light.c   # LDR digital sensing (RA1) and automatic lamp PWM control
├── security.h / .c     # Password state machine, RD6 servo control, 3s auto-close, 5s lockout
├── keypad.h / .c       # 4x4 matrix scanning with PORTB internal pull-ups and edge detection
├── display.h / .c      # 4-bit LCD driver with string caching and ISR 7-Segment multiplexing
├── build.bat           # MPLAB XC8 build script generating main.hex
└── README.md
```

## Hardware Pinout (PIC18F6722)

| Subsystem / Component | PIC18F6722 Pin(s) | Direction / Mode | Notes |
| :--- | :--- | :--- | :--- |
| Temperature Sensor (LM35) | `RA0` / `AN0` (Pin 24) | Analog Input | 10-bit ADC (`ADCON1 = 0x0E`) |
| Light Sensor (LDR1) | `RA1` (Pin 23) | Digital Input | `0` = Dark, `1` = Bright |
| Emergency Stop (`E_STOP`) | `RA2` (Pin 22) | Digital Input | Active-Low with 10 kOhm pull-up |
| 4x4 Keypad (Rows) | `RB0` – `RB3` | Digital Output | Matrix row scanning |
| 4x4 Keypad (Columns) | `RB4` – `RB7` | Digital Input | Internal pull-ups enabled (`RBPU = 0`) |
| Lamp PWM | `RC1` / `CCP2` | PWM Output | Timer2, ~500 Hz |
| Fan PWM | `RC2` / `CCP1` | PWM Output | Timer2, ~500 Hz |
| 16x2 LCD (4-bit) | `RD0` (RS), `RD1` (E), `RD2`–`RD5` (D4–D7) | Digital Output | `RW` and `VEE` tied to GND |
| Door Servo Motor | `RD6` | Digital Output | Software PWM (2 ms Open / 1 ms Close) |
| 7-Segment Segments (A–G) | `RE0` – `RE6` | Digital Output | Via 220 Ohm current-limiting resistors |
| 7-Segment Digit Select | `RF0` (Dig1), `RF1` (Dig2) | Digital Output | Active-Low Common Cathode |
| Appliance Relays | `RF2` (Fan), `RF3` (Heater), `RF4` (Lamp) | Digital Output | Driven via `2N2222` + `1N4007` |
| Buzzer & Status LEDs | `RF5` (Buzzer), `RF6` (Red), `RF7` (Green) | Digital Output | Alarm and door status indicators |
| Power & Reset | `AVDD` (19), `AVSS` (20), `MCLR` (7) | Power / Reset | +5V, GND, 10 kOhm pull-up on `MCLR` |

## Keypad Control Map

| Key(s) | Action |
| :--- | :--- |
| `=` or `0`–`9` | Open password prompt (`Enter Password:`) and input digits (masked as `*`) |
| `+` | Confirm password (`1234` unlocks door; 3 wrong attempts trigger 5s lockout) |
| `ON/C` | Clear password buffer and return to main telemetry screen |
| `/` (`÷`) | Cycle 7-Segment display mode: Temperature -> Light % -> Device Status Code |
| `*` (`×`) | Toggle operating mode between Automatic (`A`) and Manual (`M`) |
| `-` | In Manual (`M`) mode, cycle active load: Lamp -> Fan -> Heater -> All OFF |

## Build and Simulation

### Prerequisites

- **Compiler:** MPLAB XC8 (v4.00 or compatible)
- **IDE:** Visual Studio Code (or MPLAB X IDE)
- **Simulator:** Proteus 8 Professional

### Compilation

1. Update the XC8 compiler and DFP paths inside `build.bat` if your installation directory differs.
2. Run `build.bat` from the project root directory (or execute the command directly in the terminal):

```bat
xc8-cc.exe -mcpu=18F6722 main.c devices.c temperature.c light.c display.c keypad.c timer.c security.c -o main.hex
```

### Running in Proteus 8

1. Open the Proteus schematic (`.pdsprj`).
2. Double-click the `PIC18F6722` component, set **Program File** to `main.hex`, and set **Processor Clock Frequency** to `8MHz`.
3. Click **Run** to start real-time simulation.

## Team

Faculty of Artificial Intelligence, Menoufia University — Embedded Systems Project (2026–2027)

| Member | Role | Assigned Modules |
| :--- | :--- | :--- |
| Moaz Hany | System Architecture, Super-Loop, Timer0 Interrupt | `main.c`, `timer.h/.c` |
| Yahya Mohammed | Sensors, Relays, Hardware PWM, Emergency Stop | `temperature.h/.c`, `light.h/.c`, `devices.h/.c` |
| Mohammed Ahmed | Interactive Security System & Door Servo | `security.h/.c` |
| Seif El-Din Magdy | User Interface (Keypad, 4-bit LCD, 7-Segment) | `keypad.h/.c`, `display.h/.c` |
