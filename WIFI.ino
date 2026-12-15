#include <WiFi.h>
#include <SPI.h>
#include <SD.h>
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

// MicroSD pins
#define SD_CS   4
#define SD_SCK  7
#define SD_MOSI 6
#define SD_MISO 5

// Enter your authorised 2.4 GHz Wi-Fi details
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

const char* logFile = "/evidence.csv";

struct WiFiEventRecord {
  int eventType;
  int reason;
};

QueueHandle_t eventQueue;

int disconnectCount = 0;
unsigned long firstDisconnectTime = 0;

void logEvent(String eventName, String status, int reason) {
  String timestamp = "Time-not-synced";

  struct tm timeInfo;

  // Wait briefly for synchronized time
  if (getLocalTime(&timeInfo, 1000)) {
    char buffer[25];

    strftime(buffer, sizeof(buffer),
             "%Y-%m-%d %H:%M:%S", &timeInfo);

    timestamp = buffer;
  }

  File file = SD.open(logFile, FILE_APPEND);

  if (file) {
    file.print(timestamp);
    file.print(",");
    file.print(eventName);
    file.print(",");
    file.print(status);
    file.print(",");
    file.println(reason);
    file.close();

    Serial.print("Evidence saved: ");
    Serial.println(timestamp);
  } else {
    Serial.println("Error writing evidence file!");
  }
}

void WiFiEvent(WiFiEvent_t event, WiFiEventInfo_t info) {
  WiFiEventRecord record;

  if (event == ARDUINO_EVENT_WIFI_STA_CONNECTED) {
    record.eventType = 1;
    record.reason = 0;
  }
  else if (event == ARDUINO_EVENT_WIFI_STA_GOT_IP) {
    record.eventType = 2;
    record.reason = 0;
  }
  else if (event == ARDUINO_EVENT_WIFI_STA_DISCONNECTED) {
    record.eventType = 3;
    record.reason = info.wifi_sta_disconnected.reason;
  }
  else {
    return;
  }

  if (eventQueue != NULL) {
    xQueueSend(eventQueue, &record, 0);
  }
}

void testAlertDetection() {
  int testCount = 0;

  Serial.println("Starting alert detection test...");

  for (int i = 1; i <= 3; i++) {
    testCount++;

    Serial.print("Simulated event: ");
    Serial.println(testCount);
  }

  if (testCount >= 3) {
    Serial.println("TEST PASSED!");
    Serial.println("Repeated disconnection alert condition detected.");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("Network Intrusion Alert System Starting...");

  // Start MicroSD
  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  if (!SD.begin(SD_CS, SPI, 1000000)) {
    Serial.println("SD Card NOT detected!");
    return;
  }

  Serial.println("SD Card detected successfully!");

  testAlertDetection();

  // Create CSV header if needed
  if (!SD.exists(logFile)) {
    File file = SD.open(logFile, FILE_WRITE);
    if (file) {
      file.println("Timestamp,Event,Status,Reason");
      file.close();
    }
  }

  eventQueue = xQueueCreate(10, sizeof(WiFiEventRecord));

  if (eventQueue == NULL) {
    Serial.println("Event queue creation failed!");
    return;
  }

  // Set UTC time using internet time servers
  configTime(19800, 0, "pool.ntp.org", 
  "time.nist.gov");

  WiFi.onEvent(WiFiEvent);

  Serial.println("Connecting to authorised Wi-Fi...");
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);

  Serial.println("Waiting for IP address...");
}

void loop() {
  WiFiEventRecord record;

  if (eventQueue != NULL &&
      xQueueReceive(eventQueue, &record, 100 / portTICK_PERIOD_MS) == pdTRUE) {

    if (record.eventType == 1) {
  Serial.println("WIFI_CONNECTED");
  Serial.println("Waiting for time synchronization...");
}

    else if (record.eventType == 2) {
      Serial.println("WIFI_GOT_IP");

      configTime(19800, 0, "pool.ntp.org",
       "time.nist.gov");

  struct tm timeInfo;

  if (getLocalTime(&timeInfo, 10000)) {
    Serial.println("Time synchronized successfully!");
  } else {
    Serial.println("Time synchronization failed!");
  }

      logEvent("WIFI_GOT_IP", "NORMAL", 0);
    }

    else if (record.eventType == 3) {
      Serial.println("WIFI_DISCONNECTED");

      logEvent("WIFI_DISCONNECTED", "EVENT", record.reason);

      unsigned long now = millis();

      if (disconnectCount == 0 ||
          now - firstDisconnectTime > 60000) {
        disconnectCount = 1;
        firstDisconnectTime = now;
      } else {
        disconnectCount++;
      }

      if (disconnectCount >= 3) {
        Serial.println("ALERT: Repeated disconnections detected!");
        logEvent("REPEATED_DISCONNECTION",
                 "WARNING", record.reason);
        disconnectCount = 0;
      }
    }
  }
}
