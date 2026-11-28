# Source provenance and reconstruction

| Class | Artifact | Basis |
| --- | --- | --- |
| A · Recovered original material | [Uno text](../firmware/recovered/uno.ino.txt), [ESP32 text](../firmware/recovered/esp32.ino.txt), [dashboard text](../dashboard/recovered.html.txt), [Python experiment](../simulation/recovered.py.txt) | Transcribed from complete historical messages with normalized text boundaries. ESP32 credentials and the dashboard's original LAN URL were replaced with placeholders. The Python script is preserved as inert text because its original entry point loops indefinitely. |
| B · Selected final candidate | Uno, ESP32 and presentation dashboard above | Shared together immediately after the corresponding screenshot set on May 2. Each repeats an earlier same-morning message. A separate similar ESP32 sketch was considered. No deployed binary or source repository survived for comparison. |
| C · Evidence-based reconstruction | [Uno reference](../firmware/reference/uno/uno.ino), [ESP32 reference](../firmware/reference/esp32/esp32.ino), [offline demo](../dashboard/demo.html), verification harness | Later work. See change log below. |
| D · Inferred | Cross-board integration and demo-state interpretation | CSV and screenshot agreement corroborate the selected code. Physical hookup and exact network deployment remain uncertain. |
| E · Proposed or unverified | Physical distribution, autonomous sensor-triggered leak response, cloud services, pumps, calibrated flow and water quality | The surviving plots, planning notes and UI copy do not establish these outcomes. |

## Reconstruction change log

- Uno preserves pin assignments, distance conversion, IR counter and raw ADC. CSV frames terminate cleanly. Missing echo and invalid DHT readings emit `nan`. The read interval is two seconds.
- ESP32 uses a dedicated UART and a bounded parser that accepts both clean CSV and the historical trailing separator. Displays hide missing or stale telemetry and stale anomaly flags. A monotonic demonstration cycle replaces the late blocking loop. LCD and LED behavior are retained, with angle and zone recorded as intent. Wi-Fi is optional and credentials default to empty. Uptime substitutes for NTP in the reference.
- The browser edition preserves the later presentation layout, scenario allocation, timer and metric formulas. It replaces the external chart library with a local canvas rendering and removes hard-coded LAN polling and the iframe. Three malformed JavaScript interpolations were repaired or replaced. Mode controls update only browser state.
- The historical distribution plot and Python source are preserved independently. An exact raw dataset, chart notebook, original `server.py`, consolidated code document and source presentation attachments were unavailable. The surviving Markdown and TXT entries are two forms of the same chat, not separate code documents.

Original screenshots in the repository are byte-identical to the source files. Chat exports and review evidence remain outside the repository.
