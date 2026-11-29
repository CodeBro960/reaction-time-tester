# Reaction-Time & Reflex Tester

An interactive embedded electronics project built on an **Elegoo Uno R3** that measures human reaction time to the millisecond, catches premature button presses ("false starts"), and logs trial statistics over the Serial Monitor.

## Demo & Media
- **Demo Video:** [Watch Demo Clip](https://youtube.com/shorts/EbEW1R3jh50?feature=share)

### Circuit & Build Photos
![Wiring Top View](media/Wiring-top-view.png)

![Breadboard Side View](media/Breadboard-wiring-side-view.png)

![Arduino Board Top View](media/Arduinoboard-wiring-top-view.png)

![Components Top View](media/Components-top-view.png)

### Serial Monitor Output
![Serial Monitor Results](media/serial-monitor-results.png)

## Components
- Elegoo Uno R3 + USB cable
- Solderless breadboard + jumper wires
- 4-pin tactile push-button
- LED + `220Ω` current-limiting resistor
- Piezo/active buzzer *(used for audio + visual cues; optional for LED-only testing)*

## Pin Connections
| Component | Pin Connection | Notes |
| :--- | :--- | :--- |
| **Tactile Push-Button** | Digital Pin 2 & GND | Wired diagonally across the center divider; uses internal pull-up |
| **Stimulus LED** | Digital Pin 8 & GND | `220Ω` resistor wired in series with the anode (`+`) |
| **Buzzer (Optional)** | Digital Pin 9 & GND | Can be ignored when testing LED-only cues |

## Technical & Firmware Highlights
- **Non-Blocking Timing (`millis()`):** Uses `millis()` during the randomized `2000–5000 ms` countdown so premature presses immediately trigger a false-start alert instead of freezing during `delay()`.
- **Internal Pull-Up Resistor (`INPUT_PULLUP`):** Enables the microcontroller's internal pull-up on Pin 2 with an active-LOW button wiring, avoiding floating inputs and external pull-up resistors.
- **Random Delay Seeding:** Seeds `random()` using `analogRead(A0)` at startup so countdown intervals vary across rounds.
- **Hardware Debugging:** Aligning the 4-pin button across the breadboard center gap and wiring across diagonally opposite terminals resolved an unintended continuous low/shorted reading on Pin 2.

## Stimulus Results (10 Trials — Visual + Audio)
| Condition | Average Reaction Time (ms) | Best Time (ms) | Setup |
| :--- | :---: | :---: | :--- |
| **Visual + Audio** (LED + Buzzer) | `268 ms` | `210 ms` | Pin 8 LED + Pin 9 Buzzer active on cue |

**Takeaway:** Across 10 trials reacting to simultaneous LED and buzzer cues, average reaction time was **268 ms** with a best response of **210 ms**, while tracking running averages, best times, and false starts in real time.

## How to Run
1. Wire the breadboard using the pin connections table above and connect the Uno R3 via USB.
2. Open `src/reaction_time_tester.ino` in the Arduino IDE, select **Arduino Uno** and your serial port, and click **Upload**.
3. Open **Tools > Serial Monitor** at **9600 baud** and wait for the LED/buzzer cue before pressing the button.
