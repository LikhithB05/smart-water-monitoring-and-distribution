#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "model.h"

// Reconstructed reference for the classic ESP32 Dev Module. Connect no actuator.
// Leave these empty to run the serial and LCD demo without joining Wi-Fi.
constexpr char WIFI_SSID[] = "";
constexpr char WIFI_PASSWORD[] = "";
constexpr int UART_RX = 16;
constexpr int UART_TX = 17;  // Configured by the core. Leave physically disconnected.
constexpr int GREEN_LED = 25;
constexpr int RED_LED = 26;
constexpr uint32_t INPUT_TIMEOUT_MS = 6500;

WebServer server(80);
LiquidCrystal_I2C lcd(0x27, 16, 2);
String distanceVal = "--", dropVal = "--", moistureVal = "--";
String tempVal = "--", humidityVal = "--";
String lcdLine1 = "Booting", lcdLine2 = "Please wait";
String latestStatus = "Starting", anomalyStatus = "No anomaly input", timeString = "--";
#include "page.h"

Reading lastReading{};
uint32_t startedAt, lastFrameAt, lastAnomalyAt;
bool hasFrame = false, hasAnomaly = false, abnormal = false;
bool webStarted = false;
char line[128];
size_t used = 0;
bool overflow = false;
int lastZone = -1;

void acceptLine() {
  line[used] = '\0';
  if (readCsv(line, lastReading)) {
    lastFrameAt = millis();
    hasFrame = true;
  } else if (readAnomaly(line, abnormal)) {
    lastAnomalyAt = millis();
    hasAnomaly = true;
  }
}

void readTelemetry() {
  for (int count = 0; count < 256 && Serial2.available(); ++count) {
    const int byte = Serial2.read();
    if (byte == '\n') {
      if (!overflow) acceptLine();
      used = 0;
      overflow = false;
    } else if (byte != '\r' && byte >= 0) {
      if (byte == 0 || used == sizeof(line) - 1) overflow = true;
      if (!overflow) line[used++] = static_cast<char>(byte);
    }
  }
}

String displayValue(float value, unsigned int precision) {
  if (!isfinite(value)) return "--";
  return String(value, precision);
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, UART_RX, UART_TX);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  if (WIFI_SSID[0]) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    server.on("/", []() { server.send(200, "text/html; charset=utf-8", webpage()); });
  }
  startedAt = millis();
}

void loop() {
  readTelemetry();
  if (WIFI_SSID[0] && WiFi.status() == WL_CONNECTED) {
    if (!webStarted) {
      server.begin();
      Serial.println(WiFi.localIP());
      webStarted = true;
    }
    server.handleClient();
  }
  const uint32_t now = millis();
  const uint32_t elapsed = now - startedAt;
  const bool fresh = hasFrame && now - lastFrameAt < INPUT_TIMEOUT_MS;
  const bool anomalyFresh = hasAnomaly && now - lastAnomalyAt < INPUT_TIMEOUT_MS;
  const DemoDecision decision = demoDecision(elapsed, anomalyFresh && abnormal);
  const unsigned int precision[] = {1, 0, 0, 1, 1};
  String* fields[] = {&distanceVal, &dropVal, &moistureVal, &tempVal, &humidityVal};
  for (int index = 0; index < 5; ++index) {
    *fields[index] = fresh ? displayValue(lastReading.value[index], precision[index]) : "--";
  }
  latestStatus = fresh ? "UART telemetry received" : "Awaiting fresh UART telemetry";
  anomalyStatus = !anomalyFresh ? "No anomaly input" : abnormal ? "ABNORMAL USAGE" : "NORMAL";
  timeString = String(elapsed / 1000UL) + " s uptime";
  if (decision.zone != lastZone) {
    lastZone = decision.zone;
    lcdLine1 = decision.leak ? "Simulated leak" : "Demo normal";
    lcdLine2 = decision.zone == 0 ? "Intent: close" : decision.zone == 2 ? "Intent: hostel" : "Intent: cafe";
    digitalWrite(GREEN_LED, !decision.leak);
    digitalWrite(RED_LED, decision.leak);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(lcdLine1);
    lcd.setCursor(0, 1);
    lcd.print(lcdLine2);
    Serial.printf("SIMULATED ZONE %d | INTENT ANGLE %d\n", decision.zone, decision.angle);
  }
  delay(20);
}
