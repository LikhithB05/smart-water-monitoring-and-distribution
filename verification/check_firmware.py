import argparse
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description="Compile the Uno sketches with a DHT interface stub. No upload.")
parser.add_argument("--arduino-data", type=Path, required=True)
parser.add_argument("--build-dir", type=Path, default=ROOT / "build")
args = parser.parse_args()
arduino = args.arduino_data / "packages" / "arduino"
compiler = sorted((arduino / "tools" / "avr-gcc").glob("*/bin/avr-g++*"))
cores = sorted((arduino / "hardware" / "avr").glob("*/cores/arduino/Arduino.h"))
if not compiler or not cores:
    parser.error("Install the Arduino AVR Boards core and supply its Arduino data directory.")
core = cores[-1].parent
variant = core.parents[1] / "variants" / "standard"
args.build_dir.mkdir(parents=True, exist_ok=True)
with tempfile.TemporaryDirectory(dir=args.build_dir) as name:
    work = Path(name)
    (work / "DHT.h").write_text("#define DHT11 11\nclass DHT { public: DHT(int, int); void begin(); float readTemperature(); float readHumidity(); };\n")
    for relative in ("firmware/recovered/uno.ino.txt", "firmware/reference/uno/uno.ino"):
        subprocess.run([str(compiler[-1]), "-std=gnu++11", "-mmcu=atmega328p", "-DF_CPU=16000000L",
                        "-DARDUINO_AVR_UNO", "-I", str(core), "-I", str(variant), "-I", str(work),
                        "-include", "Arduino.h", "-Wall", "-Wextra", "-x", "c++", "-c",
                        str(ROOT / relative), "-o", str(work / "uno.o")], check=True)
        print(f"PASS {relative} AVR object with Arduino core {core.parents[1].name} and DHT interface stub")

