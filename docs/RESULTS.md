# Experimental evidence

| Capture | Observed result | Scope |
| --- | --- | --- |
| [Uno serial](../assets/uno-serial.png) | `CSV:6.7,0,284,28.0,60.0,` followed by a hyphen separator. | One frame. No calibration, time series or experimental repeats were recovered. |
| [ESP32 HTML](../assets/esp32-telemetry.png) | 4.4 cm, 0 IR events, ADC 503, 28.0 °C, 60.0%, time 11:41. Leak alert and anomaly `NORMAL` coexisted. | Separate snapshot. That combination is consistent with a timed fake leak and the independent anomaly flag. The DHT values coincide with fallback constants. |
| [ESP32 serial](../assets/esp32-serial.png) | Repeated zone 0 / angle 0, time 11:41. | Command intent only. No servo or flow feedback. |
| [Distribution modes](../assets/distribution-leak.jpeg) | Demo leak screen shows 20/30/30/20, 56 modeled L, ₹28, 1.4 modeled kg CO₂, eight incidents and 60% health. | The screenshot labels an automatic simulated leak. The cards do not establish delivered notifications, closed valves or measured impact. |
| [Usage chart](../assets/usage-chart.png) | Hard-coded 6 AM through noon values 82, 94, 108, 135, 112, 95 L/min. | The displayed peak at 9 AM is presentation data. |
| [Three-zone traces](../assets/simulation-traces.jpeg) | Host, cafe and apartment traces with visible apartment spike and a cafe ramp. | Synthetic evidence. No ground-truth labels, calibration dataset or validated accuracy metrics. Exact plot source unavailable. |

The recovered UI uses a modeled 50 L/min, ₹0.50/L and 0.024 kg CO₂/L to estimate cumulative impact when leaving leak mode. Health starts at 100 and falls five points per event to a floor of 15. The incident count is page-local state. These values document the presentation model rather than field performance.
