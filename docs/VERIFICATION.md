# Verification record

| Check | Result |
| --- | --- |
| Arduino Uno target object | Both Uno sketches compiled for ATmega328P using avr-g++ 7.3.0, Arduino AVR core 1.8.8 and a stub for the DHT interface. This was a compile-only check. A full library link and upload were outside the run. |
| ESP32 shared logic | MSVC x64 compiled and executed the production parser and routing function with synthetic inputs. Historical and clean CSV, unavailable values, malformed frames, exact anomaly flags and normal/close/redirect timing passed. |
| ESP32 board target | Full board build pending because the Espressif toolchain and matching LCD library were unavailable in the local environment. |
| Browser UI | Node 24 VM tests passed for local rendering logic, manual modes, timer, duplicate suppression and modeled impact. The preserved historical export reproduced its JavaScript syntax fault. Headless Chrome rendered the offline dashboard. |
| Python experiment | Fixed-input historical function checks passed for injected flow, normal sample, usage spike, sustained-flow classification, allocation cap and baseline update. |
| Hardware and external systems | Verification used synthetic inputs and software tools. No board, valve, pump, cloud service or live project network was exercised. |

Run the C++ model tests with a standard host toolchain, for example `c++ -std=c++17 verification/model_test.cpp -o model_test` followed by `./model_test`. Run `python verification/check_simulation.py` for the synthetic experiment. See [the setup guide](REPRODUCTION.md) for the AVR and browser checks.
