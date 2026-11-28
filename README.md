# Reaction-Time & Reflex Tester

An interactive embedded electronics project built on an **Elegoo Uno R3** that measures human reaction time to the millisecond, catches premature button presses ("false starts"), and compares response speeds between **visual-only** and **combined visual + auditory** cues.

## Hardware & Demo
![Top-Down Breadboard Wiring](media/wiring-top-down.jpg)

* **Demo Video:** [Watch Demo Clip](media/demo-video.mp4) *(or replace with your unlisted YouTube link)*
* **Serial Monitor Output:** ![Serial Monitor Results](media/serial-monitor-results.png)

## Components
* Elegoo Uno R3 + USB cable
* Solderless breadboard + jumper wires
* 4-pin tactile push-button
* LED + 220Ω current-limiting resistor
* Piezo/active buzzer *(used for audio + visual trials)*

## Pin Connections
| Component | Pin Connection | Notes |
| :--- | :--- | :--- |
| **Tactile Push-Button** | Digital Pin 2 & GND | Wired diagonally across the center divider; uses internal pull-up |
| **Stimulus LED** | Digital Pin 8 & GND | 220Ω resistor wired in series with the anode (`+`) |
| **Buzzer (Optional)** | Digital Pin 9 & GND | Disconnected during visual-only test trials |

## Technical & Firmware Highlights
* **Non-Blocking Timing (`millis()`):** Rather than using `delay()` during the randomized 2–5 second countdown, the loop polls `millis()` continuously so premature presses trigger an immediate false-start alert.
* **Internal Pull-Up Resistor (`INPUT_PULLUP`):** Uses the ATmega328P's built-in pull-up resistor on Pin 2, preventing floating-pin noise and removing the need for an external button resistor.
* **Hardware Debugging:** During initial breadboard testing, aligning the 4-pin button across the center gap and wiring across diagonally opposite legs eliminated a continuous shorted state on Pin 2.

## Stimulus Comparison Results (10 Trials per Condition)
| Stimulus Type | Average Reaction Time (ms) | Best Time (ms) | Setup |
| :--- | :---: | :---: | :--- |
| **Visual + Audio** (LED + Buzzer) | `XXX ms` | `XXX ms` | Pin 8 LED + Pin 9 Buzzer active |
| **Visual Only** (LED Only) | `XXX ms` | `XXX ms` | Buzzer disconnected from Pin 9 |

**Takeaway:** *(Write 1–2 sentences summarizing your actual data—for example, how many milliseconds faster your average response was with the buzzer connected vs. LED only.)*

## How to Run
1. Wire the breadboard using the pin connections table above and connect the Uno R3 via USB.
2. Open `src/reaction_time_tester.ino` in the Arduino IDE, select **Arduino Uno** and your port, and click **Upload**.
3. Open **Tools > Serial Monitor** at **9600 baud** and wait for the LED/buzzer cue before pressing the button.
