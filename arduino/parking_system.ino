#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#define ENTRY_TRIG 9
#define ENTRY_ECHO 10
#define EXIT_TRIG 11
#define EXIT_ECHO 12
#define SERVO_PIN 6
#define MAX_SPACES 10
#define DETECTION_CM 20
#define SEQUENCE_TIMEOUT_MS 1800UL
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo barrier;
int availableSpaces = MAX_SPACES;
int vehiclesInside = 0;
unsigned long barrierCloseAt = 0, sequenceStartedAt = 0;
bool barrierIsOpen = false, waitingForSecondSensor = false;
bool firstSensorWasEntry = false, laneMustClear = false;
String pendingEvent = "STARTED";

float readDistanceCm(byte trigPin, byte echoPin) {
  digitalWrite(trigPin, LOW); delayMicroseconds(3);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  unsigned long duration = pulseIn(echoPin, HIGH, 18000);
  if (duration == 0) return -1;
  return duration * 0.0343f / 2.0f;
}
bool detected(float d) { return d > 0 && d < DETECTION_CM; }
void updateLcd() {
  lcd.setCursor(0,0); lcd.print("Inside: "); lcd.print(vehiclesInside); lcd.print("       ");
  lcd.setCursor(0,1); lcd.print("Free: "); lcd.print(availableSpaces); lcd.print("         ");
}
void openBarrier() { barrier.write(90); barrierIsOpen=true; barrierCloseAt=millis()+4000UL; }
void processCrossing(bool entry) {
  if (entry && availableSpaces > 0) {
    vehiclesInside++; availableSpaces--; pendingEvent="ENTRY"; openBarrier();
  } else if (entry) {
    pendingEvent="FULL"; lcd.setCursor(0,0); lcd.print("PARKING FULL    ");
  } else if (vehiclesInside > 0) {
    vehiclesInside--; availableSpaces++; pendingEvent="EXIT"; openBarrier();
  } else {
    pendingEvent="UNEXPECTED_EXIT";
  }
  updateLcd();
}
void setup() {
  pinMode(ENTRY_TRIG,OUTPUT); pinMode(ENTRY_ECHO,INPUT);
  pinMode(EXIT_TRIG,OUTPUT); pinMode(EXIT_ECHO,INPUT);
  barrier.attach(SERVO_PIN); barrier.write(0);
  Serial.begin(9600); lcd.init(); lcd.backlight();
  lcd.setCursor(0,0); lcd.print("Smart Parking");
  lcd.setCursor(0,1); lcd.print("Dual sensor"); delay(1200); updateLcd();
}
void loop() {
  float entryDistance=readDistanceCm(ENTRY_TRIG,ENTRY_ECHO);
  delay(25);
  float exitDistance=readDistanceCm(EXIT_TRIG,EXIT_ECHO);
  bool entryDetected=detected(entryDistance), exitDetected=detected(exitDistance);

  if (!entryDetected && !exitDetected) laneMustClear=false;
  if (!laneMustClear && !waitingForSecondSensor) {
    if (entryDetected && !exitDetected) {
      waitingForSecondSensor=true; firstSensorWasEntry=true; sequenceStartedAt=millis();
    } else if (exitDetected && !entryDetected) {
      waitingForSecondSensor=true; firstSensorWasEntry=false; sequenceStartedAt=millis();
    }
  } else if (waitingForSecondSensor) {
    if (firstSensorWasEntry && exitDetected) {
      processCrossing(true); waitingForSecondSensor=false; laneMustClear=true;
    } else if (!firstSensorWasEntry && entryDetected) {
      processCrossing(false); waitingForSecondSensor=false; laneMustClear=true;
    } else if (millis()-sequenceStartedAt > SEQUENCE_TIMEOUT_MS) {
      waitingForSecondSensor=false; laneMustClear=entryDetected || exitDetected;
    }
  }
  if (barrierIsOpen && (long)(millis()-barrierCloseAt)>=0) {
    barrier.write(0); barrierIsOpen=false;
  }
  static unsigned long lastReport=0;
  if (millis()-lastReport>=500) {
    lastReport=millis();
    Serial.print("{\"vehicles\":"); Serial.print(vehiclesInside);
    Serial.print(",\"available\":"); Serial.print(availableSpaces);
    Serial.print(",\"entry_distance\":"); Serial.print(entryDistance);
    Serial.print(",\"exit_distance\":"); Serial.print(exitDistance);
    Serial.print(",\"barrier\":\""); Serial.print(barrierIsOpen?"OPEN":"CLOSED");
    Serial.print("\",\"event\":\""); Serial.print(pendingEvent);
    Serial.println("\"}"); pendingEvent="NONE";
  }
  delay(35);
}
