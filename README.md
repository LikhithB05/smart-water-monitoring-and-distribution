# AquaSense · Smart Water Monitoring and Distribution Demo

AquaSense was built for the **Water Systems challenge in the EPOCH ’26 sustainability track**. The challenge asked teams to detect leaks and abnormal consumption across distribution zones using anomaly detection instead of a single fixed usage limit, then propose an equitable redistribution and explain the decision.

The team explored that problem in three parts. A dual-board prototype collected and displayed sensor telemetry. A separate Python experiment evaluated an adaptive detector on simulated zone usage. A presentation dashboard showed how a suspected leak could change allocations and how an operator might interpret the alert.

[Open the offline dashboard](dashboard/demo.html) · [See the waveform evidence](#waveforms-and-synthetic-anomaly-detection) · [See the routing change](#routing-and-redistribution) · [Reproduce the demo](docs/REPRODUCTION.md)

![Original ESP32 telemetry dashboard showing distance, IR events, soil ADC, temperature, humidity, LCD state and alert](assets/esp32-telemetry.png)

*Original May 2 dashboard capture. The ESP32 shows a leak alert with a separate `NORMAL` anomaly field, consistent with the timed leak demonstration. The temperature and humidity match the firmware’s fallback pair.*

## What AquaSense implemented

| Feature | How it worked |
| --- | --- |
| **Read local sensor signals** | Arduino Uno measured HC-SR04 echo time, counted IR falling edges, read a soil probe’s raw ADC value, and read air temperature and humidity from a DHT11. |
| **Transfer and display telemetry** | The Uno formatted five fields as CSV at 9,600 baud. The ESP32 parsed the serial data, updated local LCD and LED status, and served an HTML dashboard over Wi-Fi. |
| **Experiment with adaptive anomaly detection** | A separate Python model updated a baseline for each of three synthetic zones. It combined deviation from baseline with time-of-day, humidity and sustained high-usage rules to generate alerts and reasons. |
| **Demonstrate routing decisions** | The late ESP32 sketch assigned 45° to cafeteria supply in normal mode and 0° to close during a timed leak. A separate abnormal-usage flag during leak mode selected 90° for hostel supply. |
| **Explain redistribution in a dashboard** | The HTML/CSS/JavaScript presentation switched between normal and leak scenarios. It showed zone allocations, a simulated alert, incident count, modeled savings and an illustrative usage curve. |

## How the pieces fit together

![Architecture from the four Uno sensor inputs through serial CSV to the ESP32, plus separate Python and browser experiments](assets/architecture.svg)

**Device path.** The Uno combined ultrasonic distance, IR count, soil ADC, temperature and humidity into one UART frame. The ESP32 displayed the current readings, local status and clock. The recovered prototype used Arduino C++, UART, I²C, Wi-Fi and HTTP. [Board, sensor and pin details](docs/ARCHITECTURE.md)

**Simulation and presentation paths.** The Python experiment modeled hostel, cafeteria and apartment usage. The four-zone browser presentation additionally included farmland. The surviving project files establish these as separate experiments. A verified connection from Python’s anomaly output to the final ESP32 and browser was unavailable.

## Waveforms and synthetic anomaly detection

![Original three stacked flow plots showing water flow in blue, adaptive baseline in green and alert markers in red](assets/anomaly-waveforms.jpeg)

*Recovered “Aqua Sense Detects Leaks & Bursts” figure. It labels the hostel as high priority, a simulated cafe leak and an apartment burst. The red markers are software alerts in synthetic plots.*

![Original interactive three-zone flow plot showing a rising cafeteria trace and a short apartment spike](assets/simulation-traces.jpeg)

*The “Live Zones” capture shows a sustained rise in the cafeteria series and a short apartment spike near sample 200. “Live” is the original plot label for the interactive demo. The source notebook and labeled validation data were unavailable.*

The recovered Python script used exponential smoothing to update each zone’s baseline and spread estimate. It scored relative deviation and increased the score for conditions such as an off-peak spike or sustained high flow. It produced a reason and a suggested reduction, with a cap on the reduction for its high-priority zone. This documents the detector’s behavior on modeled inputs. Field detection accuracy remains unknown.

## Routing and redistribution

The firmware and presentation explained the response at two levels. The ESP32 recorded which servo position it intended to select. The presentation switched the displayed share assigned to each demand zone.

| ESP32 demo state | Intended route | Angle |
| --- | --- | --- |
| Normal | Cafeteria | 45° |
| Timed leak | Close | 0° |
| Timed leak with abnormal-usage flag | Hostel | 90° |

![Original ESP32 serial monitor repeatedly reporting zone 0 and angle 0 at 11:41](assets/esp32-serial.png)

*The ESP32 log captures the close command during the demonstration. The cafeteria and hostel angles come from the recovered firmware. No valve position feedback or delivered-flow measurement survived.*

### Normal allocation

![Original normal dashboard showing 40 percent hostel, 25 percent cafeteria, 20 percent apartments and 15 percent farmland](assets/distribution-normal.png)

### Simulated leak allocation

![Original simulated leak dashboard showing 20 percent hostel, 30 percent cafeteria, 30 percent apartments and 20 percent farmland](assets/distribution-leak.jpeg)

*The scenario moves 20 percentage points away from the flagged hostel zone and reallocates them across the other three zones. The original alert text and savings cards are retained as historical evidence of the scenario. Notification delivery, reserve-tank activation, actual redistribution and measured savings remain unverified.*

## Sensor output and usage chart

![Original Arduino Uno serial monitor with CSV and a 6.7 cm ultrasonic reading](assets/uno-serial.png)

*The Uno capture shows `CSV:6.7,0,284,28.0,60.0,` followed by its debug separator. The ESP32 dashboard capture above shows 4.4 cm, zero IR events and a raw soil ADC reading of 503 in a separate snapshot. These are individual observations. Calibration, repeated trials and field measurements were unavailable.*

![Original presentation usage chart with a synthetic peak of 135 liters per minute at 9 AM](assets/usage-chart.png)

*The presentation’s six-point usage curve peaks at 135 L/min at 9 AM. The values were embedded directly in the dashboard script. [Experimental evidence and calculation notes](docs/RESULTS.md)*

## Run and verify the recovery

Open the [offline dashboard](dashboard/demo.html) in a browser and select **Force Normal Mode** or **Force Leak Mode**. The page also alternates modes every ten seconds. It runs locally with synthetic values and requires no server, board or network connection.

Run these checks from the repository root with Node.js, Python and the optional Arduino AVR toolchain.

```sh
node --test verification/dashboard.test.cjs
python verification/check_simulation.py
python verification/check_firmware.py --arduino-data /path/to/Arduino15
```

The recovery preserves the late Uno, ESP32 and dashboard versions as historical source. The reference sketches add clean CSV framing and explicit handling for stale or missing readings. Their routing output is a simulated intent log. [Reproduction guide](docs/REPRODUCTION.md) · [Source provenance](docs/SOURCE_PROVENANCE.md) · [Verification results](docs/VERIFICATION.md)

## Project context and credits

AquaSense was a team prototype for EPOCH ’26. Likhith B shared the late integration bundle and the associated May 2 screenshots. [Project credits and rights status](AUTHORS.md)
