#pragma once
#include <Arduino.h>
#include <time.h>

bool setupSD();                  // init the card only

void setClockUTC(time_t epoch);  // call once GNSS gives you the time

bool startRun();                 // create this run's file (name uses the time)

void logLine(const char* line);

void logIMU(float ax, float ay, float az,
            float gx, float gy, float gz, float temp);

void timestamp(char* buf, size_t n);                  // now public

void logTagged(const char* source, const char* data); // "time,source,data"