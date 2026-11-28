# Reproduction guide

## Offline demo and verification

Open [`dashboard/demo.html`](../dashboard/demo.html) directly. The browser buttons and ten-second timer work with synthetic inputs. The [architecture diagram](../assets/architecture.svg) and [screenshot assessment](RESULTS.md) describe the historical device view and presentation state.

```sh
node --test verification/dashboard.test.cjs
python verification/check_firmware.py --arduino-data /path/to/Arduino15
```

The AVR check uses the installed compiler and Uno core plus interface stubs. It does not upload code. The optional Python simulation is preserved as an infinite-loop artifact at [simulation/recovered.py.txt](../simulation/recovered.py.txt). The standard-library verification script [`verification/check_simulation.py`](../verification/check_simulation.py) runs selected functions with fixed inputs.

## Reference target build

The reference sketches use the Arduino sketch-folder convention. Select **Arduino Uno** for `firmware/reference/uno/uno.ino` and **ESP32 Dev Module** from the Espressif Arduino core for `firmware/reference/esp32/esp32.ino`. Select Verify to compile locally. The historical library versions are unknown. These dependencies match the interfaces in the reference.

| Target | Dependencies |
| --- | --- |
| Uno | Arduino AVR core, [Adafruit DHT sensor library](https://github.com/adafruit/DHT-sensor-library), [Adafruit Unified Sensor](https://github.com/adafruit/Adafruit_Sensor). |
| ESP32 reference | Espressif Arduino ESP32 core (`WiFi`, `WebServer`, `Wire`), an LCD library compatible with `LiquidCrystal_I2C(address, cols, rows)` and `init()`, such as [LiquidCrystal_I2C](https://github.com/johnrickman/LiquidCrystal_I2C). |
| Historical ESP32 text | The above plus [ESP32Servo](https://github.com/madhephaestus/ESP32Servo). Historical credentials are sanitized and the sketch is retained for reading. |

The default ESP32 reference has Wi-Fi disabled, reads UART2 at 9,600 baud, prints logs over USB with 115,200 baud and updates the LCD and LEDs. Only observer interfaces are present. For UART test fixtures, use `CSV:6.7,0,284,28.0,60.0` and exact flags `ANOMALY:0` or `ANOMALY:1`, each on a new line. A frame or flag becomes stale after 6.5 seconds. See [pin evidence and levels](ARCHITECTURE.md) before any powered bench work. The firmware serves plain HTTP on a trusted isolated network if separately configured with local credentials. Keep credential edits outside publication copies.
