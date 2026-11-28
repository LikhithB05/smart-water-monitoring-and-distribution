# Architecture and hardware evidence

![AquaSense system and evidence boundaries](../assets/architecture.svg)

## Acquisition and integration

| Component | Recovered configuration | Evidence and limitation |
| --- | --- | --- |
| Arduino Uno | Classic Uno board target, 9,600 baud on `Serial`. | Named in the capture and wiring note. Exact board revision and clone status unknown. |
| HC-SR04 ultrasonic sensor | TRIG D9, ECHO D10. Distance = echo duration × 0.0343 / 2 cm, timeout 25 ms. | Wiring note identifies model. No tank height, volume calibration or repeated reference measurements survived. |
| IR module | D2 falling-edge interrupt with pull-up. Read and reset under interrupt guard. | Exact module, geometry, debounce and liter conversion unknown. Counts are event proxies. |
| Analog soil probe | A0, raw ADC. | Exact module, wet/dry calibration and installation unknown. ADC counts cannot establish conductivity, TDS, pressure or hardness. |
| DHT11 | D7. | Air temperature and relative humidity. Original 28 °C / 60% fallback overlaps both screenshots. |
| ESP32 Dev Module | Final sketch used `Serial` at 9,600, earlier versions used `Serial2`. | Board menu visible in ESP32 log. Exact module variant and final physical RX connection unknown. |
| LCD and LEDs | I²C LCD 0x27, 16×2. Green GPIO25, red GPIO26. | LCD text is mirrored in HTML. SDA21/SCL22 are explicitly selected in the reference for a classic ESP32 board. |
| Servo intent | GPIO13 in historical code, 0° close, 45° cafeteria, 90° hostel. | Code and serial intent recovered. Servo model, plumbing, movement, valve sealing and actual delivered flow unverified. |

The historical wiring note proposed Uno TX/D1 through a divider to ESP32 GPIO16 with common ground, matching earlier `Serial2` sketches. The selected late parser instead used `Serial`, which typically maps to UART0 on classic ESP32 targets. The reference explicitly selects GPIO16 as `Serial2` RX and separates USB debug. Use suitable 5 V to 3.3 V translation for Uno TX, common ground and board-specific pin verification. Leave ESP32 UART TX and actuator outputs disconnected. [Uno electrical and pin documentation](https://store.arduino.cc/products/arduino-uno-rev3) · [ESP32 UART API](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/serial.html)

## Firmware and UI dataflow

1. Uno triggers the ultrasonic measurement, snapshots IR edges, samples A0 and reads the DHT11. It emits `CSV:distance,edges,adc,temp,humidity` plus human-readable debug lines. The historical message appended a comma and separator to the CSV line.
2. ESP32 reads UART telemetry and a separate `ANOMALY:0` or `ANOMALY:1` flag. Historical Uno code emits telemetry only. An active sender of the standalone flag was not recovered.
3. The late ESP32 normal counter enters a fake leak after five normal loop iterations. A 5,000 ms elapsed check clears it. It sets LED and LCD states, writes a servo angle and serves HTML at `/` on TCP port 80, with a 2-second page refresh. Time comes from NTP with a UTC+05:30 offset. The reconstruction uses elapsed time, nullable readings, retryable Wi-Fi startup and bounded UART parsing, with no servo output.
4. The presentation page embedded the device page in an iframe and tried to poll its HTML every 1.5 seconds using `fetch`. Its text matching and ten-second synthetic toggle could both change display state. The device sketch provided no cross-origin response headers. Browser origin restrictions and the recovered JavaScript syntax would affect the proposed integration. The reproduced offline dashboard uses only synthetic state.
5. The Python detector modeled hostel, cafe and apartment flow. Its standard-deviation-like scale is a smoothed absolute deviation. The baseline updates before scoring, and continuous usage can raise score above the initial cap. Printed confidence is a score-derived heuristic. Neither the notebook algorithm nor an active serial bridge from this script to the final ESP32 has been established.

Earlier branches explored Wi-Fi station, Wi-Fi AP, serial-only hosting, LCD variants, Welford-style scoring and relay snippets. A proposed relay, pump, Raspberry Pi, TDS sensing, cloud logging, MQTT and physical four-zone optimization lack joint evidence in the late bundle and captures.
