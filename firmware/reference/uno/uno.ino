#include <DHT.h>

// Reconstructed serial framing and sensor-failure handling. See docs/SOURCE_PROVENANCE.md.

// ---- Pins ----
#define TRIG_PIN      9
#define ECHO_PIN      10
#define IR_PIN        2
#define MOISTURE_PIN  A0
#define DHT_PIN       7
#define DHT_TYPE      DHT11

DHT dht(DHT_PIN, DHT_TYPE);

volatile unsigned int dropCount = 0;

void onDrop() {
  dropCount++;
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IR_PIN, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(IR_PIN), onDrop, FALLING);

  dht.begin();
  delay(2000);

  Serial.println("\n======================================");
  Serial.println("   SMART WATER MONITORING SYSTEM");
  Serial.println("======================================");
}

// ---------------- ULTRASONIC ----------------
float readUltrasonic() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration <= 0) return NAN;

  return (duration * 0.0343f) / 2.0f;
}

// ---------------- LOOP ----------------
void loop() {
  float ultraCm = readUltrasonic();

  noInterrupts();
  unsigned int drops = dropCount;
  dropCount = 0;
  interrupts();

  int moisture = analogRead(MOISTURE_PIN);

  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  if (isnan(temp) || temp < -10 || temp > 80) temp = NAN;
  if (isnan(hum)  || hum  < 0   || hum  > 100) hum = NAN;



  // ----------- CSV (for ESP32) -----------
  Serial.print("CSV:");
  Serial.print(ultraCm, 1); Serial.print(",");
  Serial.print(drops);      Serial.print(",");
  Serial.print(moisture);   Serial.print(",");
  Serial.print(temp, 1);    Serial.print(",");
  Serial.println(hum, 1);


  // ----------- PRETTY PRINT -----------
  Serial.println("--------------------------------------");

  Serial.print("Distance      : "); Serial.print(ultraCm, 1); Serial.println(" cm");
  Serial.print("Water Drops   : "); Serial.println(drops);
  

  
  Serial.print("Soil Moisture : "); Serial.println(moisture);
  Serial.print("Temperature   : "); Serial.print(temp, 1); Serial.println(" °C");
  Serial.print("Humidity      : "); Serial.print(hum, 1); Serial.println(" %");

  Serial.println("--------------------------------------\n");

  delay(2000);
}
