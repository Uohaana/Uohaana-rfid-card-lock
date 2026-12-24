#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>

// Pins
const int SS_PIN = 7;
const int RST_PIN = 3;
const int SERVO_PIN = 2;
const int GREEN_LED = 0;
const int RED_LED = 1;
const int BUZZER_PIN = 21;

// Settings you can change
const int homeAngle = 0;              // servo original position
const int moveAngle = 180;            // degrees to move (positive)
const unsigned long holdTime = 10000; // ms before returning
const unsigned long buzzerTime = 500; // ms, not more than holdTime
const int buzzerFreq = 2000;          // Hz

MFRC522 rfid(SS_PIN, RST_PIN);
Servo servo;

// Makes a tone on a passive buzzer
void beep(int freq, unsigned long ms)
{
  int halfPeriod = 500000 / freq;
  unsigned long start = millis();
  while (millis() - start < ms)
  {
    digitalWrite(BUZZER_PIN, HIGH);
    delayMicroseconds(halfPeriod);
    digitalWrite(BUZZER_PIN, LOW);
    delayMicroseconds(halfPeriod);
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  SPI.begin(4, 5, 6, SS_PIN); // SCK, MISO, MOSI, SS
  rfid.PCD_Init();
  servo.setPeriodHertz(50);
  servo.attach(SERVO_PIN, 500, 2400);
  servo.write(homeAngle);
  digitalWrite(RED_LED, HIGH); // waiting for a card
}

void loop()
{
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
    return;
  Serial.println("Card detected");
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  servo.write(homeAngle + moveAngle);
  beep(buzzerFreq, buzzerTime); // first 3 seconds
  delay(holdTime - buzzerTime); // remaining 12 seconds
  servo.write(homeAngle);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  rfid.PICC_HaltA();
}