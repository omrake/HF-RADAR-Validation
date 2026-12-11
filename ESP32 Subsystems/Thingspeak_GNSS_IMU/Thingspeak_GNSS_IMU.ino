#include <IMU_Readings.h>
#include <gnssUpload.h>
#include <SDCardWrite.h>

// IMU pins
#define SDA_PIN 12
#define SCL_PIN 11

// ThingSpeak MQTT
#define THINGSPEAK_MQTT_USERNAME  "PC8WHQ4CJBsfAh8aLzImAiE"
#define THINGSPEAK_MQTT_CLIENT_ID "PC8WHQ4CJBsfAh8aLzImAiE"
#define THINGSPEAK_MQTT_PASSWORD  "gF4KNHHIsXylj+/1QxnCb1K4"

#define THINGSPEAK_CHANNEL_ID "3502498"
#define THINGSPEAK_TOPIC "channels/" THINGSPEAK_CHANNEL_ID "/publish"

/*
Built by the HF Radar SENSE Enterprise team

 !CHANGES NEEDED TO BE MADE!
* Make sure that Loop GNSS will run, as it may stop at IMU
* Integrate SD card code once completed

*/


void setup() {
  Serial.begin(115200);

  while (!Serial) { delay(10); }

  setupSD();
  setupGNSS();
  startRun();
  setupIMU();
  
}

void loop(){
  loopIMU();
  loopGNSS();
}


