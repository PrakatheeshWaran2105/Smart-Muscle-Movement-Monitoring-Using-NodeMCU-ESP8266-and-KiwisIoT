
#include <ESP8266WiFi.h>
#include <Wire.h>
#include <KiwisIoT.h>
#include <math.h>

// ------------ WIFI SETTINGS ------------
const char* ssid = "wifiname";
const char* password = "wifipassword";

// ------------ KIWISIOT SETTINGS ------------
const char* topic = "dash_ID";

KiwisIoT kiwisiot(ssid, password, topic);

// ------------ PIN CONFIGURATION ------------
#define MPU_SDA D2
#define MPU_SCL D1

#define RED_LED D5
#define GREEN_LED D6
#define BUZZER D7

// ------------ MPU6050 SETTINGS ------------
#define MPU6050_ADDR 0x68

// ------------ VARIABLES ------------
float accelX = 0;
float accelY = 0;
float accelZ = 0;

float movementIntensity = 0;

String movementStatus = "NORMAL";

int contractionStatus = 0;
int alertStatus = 0;

unsigned long previousMPU = 0;
unsigned long previousCloud = 0;
unsigned long previousPrint = 0;

const unsigned long MPU_INTERVAL = 100;
const unsigned long CLOUD_INTERVAL = 5000;
const unsigned long PRINT_INTERVAL = 2000;

// ------------ MPU6050 INITIALIZATION ------------
bool initializeMPU6050() {

  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);

  if (Wire.endTransmission() != 0) {
    Serial.println("MPU6050 not detected!");
    return false;
  }

  // Accelerometer range +/- 2g
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x1C);
  Wire.write(0x00);
  Wire.endTransmission();

  Serial.println("MPU6050 Connected Successfully");

  return true;
}

// ------------ READ MPU6050 ------------
bool readMPU6050() {

  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  if (Wire.requestFrom(MPU6050_ADDR, 6, true) != 6) {
    return false;
  }

  int16_t rawX = (Wire.read() << 8) | Wire.read();
  int16_t rawY = (Wire.read() << 8) | Wire.read();
  int16_t rawZ = (Wire.read() << 8) | Wire.read();

  accelX = rawX / 16384.0;
  accelY = rawY / 16384.0;
  accelZ = rawZ / 16384.0;

  return true;
}

// ------------ MOVEMENT DETECTION ------------
void calculateMovement() {

  float magnitude = sqrt(
    accelX * accelX +
    accelY * accelY +
    accelZ * accelZ
  );

  // Remove approximate gravity component
  movementIntensity = fabs(magnitude - 1.0) * 100.0;

  if (movementIntensity < 8) {

    movementStatus = "NORMAL";
    contractionStatus = 0;
    alertStatus = 0;

  }
  else if (movementIntensity < 30) {

    movementStatus = "LOW";
    contractionStatus = 1;
    alertStatus = 0;

  }
  else if (movementIntensity < 70) {

    movementStatus = "MODERATE";
    contractionStatus = 1;
    alertStatus = 0;

  }
  else {

    movementStatus = "HIGH";
    contractionStatus = 1;
    alertStatus = 1;

  }

  // LED indication
  if (alertStatus == 1) {

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);

  } else {

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);

  }

  // Buzzer alert
  digitalWrite(BUZZER, alertStatus ? HIGH : LOW);
}

// ------------ SEND DATA TO KIWISIOT ------------
void sendToKiwisIoT() {

  int movementValue = 0;

  if (movementStatus == "LOW") {
    movementValue = 1;
  }
  else if (movementStatus == "MODERATE") {
    movementValue = 2;
  }
  else if (movementStatus == "HIGH") {
    movementValue = 3;
  }

  // Channel 0: Movement Intensity
  // Channel 1: Movement Level
  // Channel 2: Contraction-like Movement Status
  // Channel 3: Alert Status

  kiwisiot.send("0", movementIntensity);
  kiwisiot.send("1", movementValue);
  kiwisiot.send("2", contractionStatus);
  kiwisiot.send("3", alertStatus);

  Serial.println("[TX] Data sent to KiwisIoT");
}

// ------------ SETUP ------------
void setup() {

  Serial.begin(115200);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(BUZZER, LOW);

  Wire.begin(MPU_SDA, MPU_SCL);

  Serial.println();
  Serial.println("SMART MUSCLE MOVEMENT MONITORING");
  Serial.println("--------------------------------");

  if (!initializeMPU6050()) {
    Serial.println("Check MPU6050 connections.");
  }

  kiwisiot.begin();

  Serial.println("System Initialized");
}

// ------------ MAIN LOOP ------------
void loop() {

  kiwisiot.run();

  unsigned long currentTime = millis();

  // Read MPU6050
  if (currentTime - previousMPU >= MPU_INTERVAL) {

    previousMPU = currentTime;

    if (readMPU6050()) {
      calculateMovement();
    } else {
      Serial.println("MPU6050 reading error!");
    }
  }

  // Send data to KiwisIoT
  if (currentTime - previousCloud >= CLOUD_INTERVAL) {

    previousCloud = currentTime;

    sendToKiwisIoT();
  }

  // Serial Monitor
  if (currentTime - previousPrint >= PRINT_INTERVAL) {

    previousPrint = currentTime;

    Serial.println();
    Serial.println("===== MUSCLE MOVEMENT STATUS =====");

    Serial.print("Acceleration X: ");
    Serial.println(accelX);

    Serial.print("Acceleration Y: ");
    Serial.println(accelY);

    Serial.print("Acceleration Z: ");
    Serial.println(accelZ);

    Serial.print("Movement Intensity: ");
    Serial.println(movementIntensity);

    Serial.print("Movement Status: ");
    Serial.println(movementStatus);

    Serial.print("Movement Detected: ");
    Serial.println(contractionStatus);

    Serial.print("Alert Status: ");
    Serial.println(alertStatus);

    Serial.println("==================================");
  }

  delay(10);
}
