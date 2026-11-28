#pragma once
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct Reading {
  float value[5];
};

inline bool readCsv(const char* line, Reading& reading) {
  if (strncmp(line, "CSV:", 4) != 0) return false;
  const float maxValue[] = {500, 65535, 1023, 80, 100};
  Reading parsed{};
  const char* field = line + 4;
  for (int index = 0; index < 5; ++index) {
    char* end = nullptr;
    const float value = static_cast<float>(strtod(field, &end));
    if (end == field || (*end != ',' && *end != '\0')) return false;
    const bool mayBeMissing = index == 0 || index == 3 || index == 4;
    const bool mustBeInteger = index == 1 || index == 2;
    if (isnan(value)) {
      if (!mayBeMissing || end - field != 3 || strncmp(field, "nan", 3) != 0) return false;
    } else if (!isfinite(value) || value < (index == 3 ? -10 : 0) ||
               value > maxValue[index] || (mustBeInteger && floorf(value) != value)) {
      return false;
    }
    parsed.value[index] = value;
    if (index < 4) {
      if (*end != ',') return false;
      field = end + 1;
    } else if (*end != '\0') {
      // The recovered Uno put a comma and a hyphen separator on its CSV line.
      ++end;
      while (*end == '-') ++end;
      if (*end != '\0') return false;
    }
  }
  reading = parsed;
  return true;
}

inline bool readAnomaly(const char* line, bool& abnormal) {
  if (strcmp(line, "ANOMALY:0") == 0 || strcmp(line, "ANOMALY:1") == 0) {
    abnormal = line[8] == '1';
    return true;
  }
  return false;
}

struct DemoDecision {
  bool leak;
  uint8_t zone;
  uint8_t angle;
};

inline DemoDecision demoDecision(uint32_t elapsedMs, bool abnormal) {
  const bool leak = elapsedMs % 10000 >= 5000;
  if (!leak) return {false, 1, 45};
  if (abnormal) return {true, 2, 90};
  return {true, 0, 0};
}
