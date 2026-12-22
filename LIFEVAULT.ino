/*
 * ============================================================
 * PROJECT NAME : LIFEVAULT
 * TAGLINE      : Breathe Smarter. Live Better.
 * PROJECT TYPE : Smart Natural Ventilation System
 * CONTROLLER   : ESP32
 * TEAM         : ELECTRO-X
 * INSTITUTION  : KPR Institute of Engineering and Technology
 * EVENT        : Fusion Hackathon 2026
 * ============================================================
 *
 * DESCRIPTION:
 * LIFEVAULT is an intelligent natural ventilation prototype
 * that monitors indoor and outdoor temperature and humidity.
 *
 * The ESP32 processes sensor readings and controls a servo
 * motor connected to a demonstration window mechanism.
 * An OLED display provides real-time temperature information.
 *
 * ============================================================
 */

#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

// ---------------- HARDWARE CONFIGURATION ----------------

#define INDOOR_SENSOR_PIN   4
#define OUTDOOR_SENSOR_PIN  5
#define SERVO_PIN           18

#define DHT_TYPE DHT22

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS  0x3C

// Example settings: verify with actual hardware.
#define OPEN_THRESHOLD  2.0

#define WINDOW_OPEN_ANGLE    90
#define WINDOW_CLOSED_ANGLE  0

#define SENSOR_INTERVAL 2500

// ---------------- COMPONENT INITIALIZATION ----------------

DHT indoorSensor(INDOOR_SENSOR_PIN, DHT_TYPE);
DHT outdoorSensor(OUTDOOR_SENSOR_PIN, DHT_TYPE);

Adafruit_SSD1306 oled(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

Servo windowServo;

// ---------------- ENVIRONMENTAL DATA ----------------

float indoorTemperature = NAN;
float outdoorTemperature = NAN;

float indoorHumidity = NAN;
float outdoorHumidity = NAN;

bool windowOpen = false;
bool oledAvailable = false;

unsigned long previousMillis = 0;

// ---------------- FUNCTION DECLARATIONS ----------------

void initializeSystem();
bool collectSensorData();
void processVentilation();
void controlWindow(bool open);
void updateOLED();
void displaySerialData();

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  initializeSystem();

}

// ---------------- SYSTEM INITIALIZATION ----------------

void initializeSystem() {

  Serial.println();
  Serial.println("================================");
  Serial.println("       LIFEVAULT SYSTEM");
  Serial.println("   SMART NATURAL VENTILATION");
  Serial.println("================================");

  indoorSensor.begin();
  outdoorSensor.begin();

  Wire.begin();

  oledAvailable = oled.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDRESS
  );

  if (oledAvailable) {

    oled.clearDisplay();
    oled.setTextColor(SSD1306_WHITE);
    oled.setTextSize(1);
    oled.setCursor(0, 0);

    oled.println("LIFEVAULT");
    oled.println("System Initializing...");

    oled.display();

  } else {

    Serial.println("OLED initialization failed.");

  }

  windowServo.setPeriodHertz(50);
  windowServo.attach(SERVO_PIN, 500, 2400);

  controlWindow(false);

  Serial.println("Initialization completed.");

}

// ---------------- MAIN CONTROL LOOP ----------------

void loop() {

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= SENSOR_INTERVAL) {

    previousMillis = currentMillis;

    if (collectSensorData()) {

      processVentilation();

      displaySerialData();

    } else {

      Serial.println(
        "ERROR: Invalid sensor data. Decision skipped."
      );

    }

    updateOLED();

  }

}

// ---------------- SENSOR DATA COLLECTION ----------------

bool collectSensorData() {

  indoorTemperature = indoorSensor.readTemperature();
  indoorHumidity = indoorSensor.readHumidity();

  outdoorTemperature = outdoorSensor.readTemperature();
  outdoorHumidity = outdoorSensor.readHumidity();

  if (
    isnan(indoorTemperature) ||
    isnan(indoorHumidity) ||
    isnan(outdoorTemperature) ||
    isnan(outdoorHumidity)
  ) {

    return false;

  }

  return true;

}

// ---------------- VENTILATION PROCESSING ----------------

void processVentilation() {

  bool suitableForVentilation =
    indoorTemperature >
    outdoorTemperature + OPEN_THRESHOLD;

  if (suitableForVentilation) {

    controlWindow(true);

  } else {

    controlWindow(false);

  }

}

// ---------------- AUTOMATIC WINDOW CONTROL ----------------

void controlWindow(bool open) {

  if (open == windowOpen) {
    return;
  }

  if (open) {

    windowServo.write(WINDOW_OPEN_ANGLE);

    windowOpen = true;

    Serial.println("VENTILATION STATUS: WINDOW OPEN");

  } else {

    windowServo.write(WINDOW_CLOSED_ANGLE);

    windowOpen = false;

    Serial.println("VENTILATION STATUS: WINDOW CLOSED");

  }

}

// ---------------- OLED DISPLAY ----------------

void updateOLED() {

  if (!oledAvailable) {
    return;
  }

  oled.clearDisplay();

  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);

  oled.setCursor(0, 0);

  oled.println("LIFEVAULT");
  oled.println("----------------");

  if (
    isnan(indoorTemperature) ||
    isnan(outdoorTemperature)
  ) {

    oled.println("Sensor Error");
    oled.println("Check connections");

  } else {

    oled.print("Indoor Temp: ");
    oled.print(indoorTemperature, 1);
    oled.println(" C");

    oled.print("Outdoor Temp: ");
    oled.print(outdoorTemperature, 1);
    oled.println(" C");

    oled.println("----------------");

    oled.print("Window: ");

    oled.println(
      windowOpen ? "OPEN" : "CLOSED"
    );

  }

  oled.display();

}

// ---------------- SERIAL MONITOR ----------------

void displaySerialData() {

  Serial.println();
  Serial.println("========== LIFEVAULT DATA ==========");

  Serial.print("Indoor Temperature: ");
  Serial.print(indoorTemperature);
  Serial.println(" C");

  Serial.print("Indoor Humidity: ");
  Serial.print(indoorHumidity);
  Serial.println(" %");

  Serial.print("Outdoor Temperature: ");
  Serial.print(outdoorTemperature);
  Serial.println(" C");

  Serial.print("Outdoor Humidity: ");
  Serial.print(outdoorHumidity);
  Serial.println(" %");

  Serial.print("Window Status: ");

  Serial.println(
    windowOpen ? "OPEN" : "CLOSED"
  );

  Serial.println("====================================");

}