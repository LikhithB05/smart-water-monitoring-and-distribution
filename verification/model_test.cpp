#include "../firmware/reference/esp32/model.h"
#include <assert.h>
#include <stdio.h>

int main() {
  Reading reading{};
  assert(readCsv("CSV:6.7,0,284,28.0,60.0,----------------", reading));
  assert(fabs(reading.value[0] - 6.7f) < 0.0001f && reading.value[2] == 284);
  assert(readCsv("CSV:4.4,0,503,28.0,60.0", reading));
  assert(reading.value[4] == 60.0f);
  assert(readCsv("CSV:nan,0,0,nan,nan", reading));
  assert(isnan(reading.value[0]) && isnan(reading.value[3]) && isnan(reading.value[4]));
  assert(!readCsv("CSV:4,0,1024,28,60", reading));
  assert(!readCsv("CSV:4,-1,503,28,60", reading));
  assert(!readCsv("CSV:4,0,503,28,101", reading));
  assert(!readCsv("CSV:4,1.5,503,28,60", reading));
  assert(!readCsv("CSV:4,0,nan,28,60", reading));
  assert(!readCsv("CSV:4,0,503,inf,60", reading));
  assert(!readCsv("CSV:4,0,503,28", reading));
  assert(!readCsv("CSV:4,0,503,28,60,extra", reading));
  assert(!readCsv("DATA:4,0,503,28,60", reading));
  assert(isnan(reading.value[4]));

  bool abnormal = false;
  assert(readAnomaly("ANOMALY:1", abnormal) && abnormal);
  assert(!readAnomaly("ANOMALY:10", abnormal) && abnormal);
  assert(readAnomaly("ANOMALY:0", abnormal) && !abnormal);
  auto normal = demoDecision(4999, true);
  assert(!normal.leak && normal.zone == 1 && normal.angle == 45);
  auto leak = demoDecision(5000, false);
  assert(leak.leak && leak.zone == 0 && leak.angle == 0);
  auto redirect = demoDecision(9999, true);
  assert(redirect.leak && redirect.zone == 2 && redirect.angle == 90);
  assert(!demoDecision(10000, true).leak);
  puts("PASS ESP32 shared model: historical/current CSV, invalid and missing fields, anomaly flags and all routing boundaries");
}

