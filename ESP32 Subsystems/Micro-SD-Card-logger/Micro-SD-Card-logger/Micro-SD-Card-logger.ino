#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// define pins (pin numbers will change from these temporary values)
#define SD_MOSI 17
#define SD_MISO 16
#define SD_SCK 18
#define SD_CS 8
#define SDA 12
#define SCL 11

// define mpu board
Adafruit_MPU6050 mpu;


// define file for data
File buoyData;

void setup() {
  Serial.begin(9600);
  File testFile;
  while (!Serial) {
    ;
  }

Serial.println("Initializing SD card"); // wait for SD card to initialize
SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
if (!SD.begin(SD_CS, SPI)) {
  Serial.println("Initialization failed");
  while(1);
}

Wire.begin(SDA, SCL);
if (!mpu.begin(0x68, &Wire))
{
  Serial.println("MPU6050 not found");
  while (1);
}

Serial.println("Initialization complete");

// write a test line
  testFile = SD.open("/test.txt", FILE_WRITE);
  if (testFile) {
    testFile.println("hello from the buoy");
    testFile.close();
    Serial.println("Write done");
  } else {
    Serial.println("Could not open file for writing");
  }


  // read it back to confirm
  testFile = SD.open("/test.txt", FILE_READ);
  if (testFile) {
    Serial.print("File size: ");
    Serial.print(testFile.size());
    Serial.println(" bytes");
    Serial.println("Contents:");
    while (testFile.available()) {
      Serial.write(testFile.read());
    }
    testFile.close();
  } else {
    Serial.println("Could not open file for reading");
  }
}

/*
//check if file exists
if (!SD.exists("/dataTextFile.csv")) {
    buoyData = SD.open("/dataTextFile.csv", FILE_WRITE);

   // write to file
    if (buoyData) {
      Serial.println("Writing headers to dataTextFile.csv");
      buoyData.println("ax,ay,az,gx,gy,gz,lat,lon,temp");
      buoyData.close();
    } else {
    Serial.println("Error writing headers");
    }
  }
  */

void loop() {}

/*
void loop() {

  sensors_event_t a, g, t;
  mpu.getEvent(&a, &g, &t);
  float temp = t.temperature;
  
  float ax = a.acceleration.x;
  float ay = a.acceleration.y;
  float az = a.acceleration.z;

  float gx = g.gyro.x;
  float gy = g.gyro.y;
  float gz = g.gyro.z;

  buoyData = SD.open("dataTextFile.csv", FILE_APPEND);

  if (buoyData) {
    Serial.println("Writing data to dataTextFile.csv");

    buoyData.print(ax);
    buoyData.print(",");

    buoyData.print(ay);
    buoyData.print(",");

    buoyData.print(az);
    buoyData.print(",");

    buoyData.print(gx);
    buoyData.print(",");

    buoyData.print(gy);
    buoyData.print(",");

    buoyData.print(gz);
    buoyData.print(",");

    buoyData.println(temp);
    buoyData.close();  

    } else {
    Serial.println("Error opening file");
    }
    

delay(2000);
}
*/
