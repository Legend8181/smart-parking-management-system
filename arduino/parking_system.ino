#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

#define TRIG_PIN 9
#define ECHO_PIN 10
#define SERVO_PIN 6
#define MAX_SPACES 10
#define DETECTION_CM 20

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo barrier;
int availableSpaces = MAX_SPACES;
int vehicles = 0;
bool vehicleDetected = false;
unsigned long barrierCloseAt = 0;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * 0.0343f / 2.0f;
}

void updateLcd() {
  lcd.setCursor(0, 0);
  lcd.print("Cars: ");
  lcd.print(vehicles);
  lcd.print("       ");
  lcd.setCursor(0, 1);
  lcd.print("Free: ");
  lcd.print(availableSpaces);
  lcd.print("       ");
}

void openBarrier() {
  barrier.write(90);
  barrierCloseAt = millis() + 4000;
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  barrier.attach(SERVO_PIN);
  barrier.write(0);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Parking");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1200);
  updateLcd();
}

void loop() {
  float distance = readDistanceCm();
  bool detectedNow = distance > 0 && distance < DETECTION_CM;

  // Count one arrival per detection; require the sensor area to clear
  // before another vehicle can be counted.
  if (detectedNow && !vehicleDetected) {
    vehicleDetected = true;
    if (availableSpaces > 0) {
      availableSpaces--;
      vehicles++;
      openBarrier();
    } else {
      lcd.setCursor(0, 0);
      lcd.print("PARKING FULL    ");
    }
    updateLcd();
  }
  if (!detectedNow) vehicleDetected = false;

  if (barrierCloseAt != 0 && (long)(millis() - barrierCloseAt) >= 0) {
    barrier.write(0);
    barrierCloseAt = 0;
  }

  static unsigned long lastReport = 0;
  if (millis() - lastReport >= 500) {
    lastReport = millis();
    Serial.print("{\"vehicles\":");
    Serial.print(vehicles);
    Serial.print(",\"available\":");
    Serial.print(availableSpaces);
    Serial.print(",\"distance\":");
    Serial.print(distance);
    Serial.print(",\"barrier\":\"");
    Serial.print(barrierCloseAt ? "OPEN" : "CLOSED");
    Serial.println("\"}");
  }
  delay(50);
}
