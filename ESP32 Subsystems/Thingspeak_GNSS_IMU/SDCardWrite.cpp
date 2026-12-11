#include "SDCardWrite.h"
#include <SPI.h>
#include <SD.h>
#include <sys/time.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

#define SD_MOSI 17
#define SD_MISO 16
#define SD_SCK  18
#define SD_CS   8

static File logFile;
static SemaphoreHandle_t sdMutex = nullptr;
static bool clockSet = false;
static uint32_t lastFlushMs = 0;

void logTagged(const char* source, const char* data) {
  char ts[32], line[192];
  timestamp(ts, sizeof(ts));
  snprintf(line, sizeof(line), "%s,%s,%s", ts, source, data);
  logLine(line);
}

bool setupSD() {
  sdMutex = xSemaphoreCreateMutex();
  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS, SPI)) {
    Serial.println("SD initialization failed");
    return false;
  }
  return true;
}

void setClockUTC(time_t epoch) {
  struct timeval tv = { epoch, 0 };
  settimeofday(&tv, nullptr);
  clockSet = true;
}

// "2026-12-09 14:30:12.345" (UTC)
void timestamp(char* buf, size_t n) {
  struct timeval tv;
  gettimeofday(&tv, nullptr);
  struct tm t;
  gmtime_r(&tv.tv_sec, &t);
  size_t len = strftime(buf, n, "%Y-%m-%d %H:%M:%S", &t);
  snprintf(buf + len, n - len, ".%03d", (int)(tv.tv_usec / 1000));
}

bool startRun() {
  char name[40];
  if (clockSet) {
    time_t now = time(nullptr);
    struct tm t;
    gmtime_r(&now, &t);
    strftime(name, sizeof(name), "/run_%Y%m%d_%H%M%S.csv", &t);
  } else {
    // no time yet: fall back to a counter so a run never fails to start
    for (int i = 1; i < 10000; i++) {
      snprintf(name, sizeof(name), "/run_%04d.csv", i);
      if (!SD.exists(name)) break;
    }
  }

  logFile = SD.open(name, FILE_WRITE);
  if (!logFile) {
    Serial.println("Could not open log file");
    return false;
  }
  Serial.print("Logging to ");
  Serial.println(name);
  logFile.println("time_utc,source,v1,v2,v3,v4,v5,v6,v7");
  logFile.flush();
  return true;
}

void logLine(const char* line) {
  if (!logFile || !sdMutex) return;
  xSemaphoreTake(sdMutex, portMAX_DELAY);
  logFile.println(line);
  if (millis() - lastFlushMs >= 1000) {   // flush about once a second
    logFile.flush();
    lastFlushMs = millis();
  }
  xSemaphoreGive(sdMutex);
}

void logIMU(float ax, float ay, float az,
            float gx, float gy, float gz, float temp) {
  char ts[32], line[160];
  timestamp(ts, sizeof(ts));
  snprintf(line, sizeof(line), "%s,IMU,%.3f,%.3f,%.3f,%.4f,%.4f,%.4f,%.2f",
           ts, ax, ay, az, gx, gy, gz, temp);
  logLine(line);
}