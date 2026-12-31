#include <Wire.h>
#include "Grove_I2C_Motor_Driver.h"
#define TRIG 4
#define ECHO 6
#define LED  7
#define ADDR 0x0F
#define SAFE_DIST  30
#define WARN_DIST  15
#define SPD_NORMAL 70
#define SPD_SLOW   40
#define SPD_BACK   55
#define SPD_TURN   60
#define BACK_MS    500
#define TURN_MS    600
#define BLOCK_MS   700
int  turnFlip = 0;
unsigned long blockedSince = 0;
long lastBlink = 0; bool blinkOn = false;
long getDistRaw() {   digitalWrite(TRIG, LOW);
delayMicroseconds(2);
digitalWrite(TRIG, HIGH);
delayMicroseconds(10);
digitalWrite(TRIG, LOW);
  long d = pulseIn(ECHO, HIGH, 30000UL);
  if (d == 0) return 999;
return (d * 0.0343) / 2.0;
}
long getDistFilt() {
  long a[5];
  for (int i = 0; i < 5; i++) { a[i] =
getDistRaw(); delay(15); }   for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4 - i; j++)
      if (a[j] > a[j + 1]) { long t = a[j]; a[j]
= a[j + 1]; a[j + 1] = t; }
  return a[2];
}
void stopCar() {
  Motor.stop(MOTOR1);
  Motor.stop(MOTOR2);
}
void fwd(int spd) {
  Motor.speed(MOTOR1, spd);
  Motor.speed(MOTOR2, spd);
}
void turnR(int spd, int ms) {   Motor.speed(MOTOR1, spd);
  Motor.speed(MOTOR2, -spd);
  delay(ms);
stopCar();
}
void turnL(int spd, int ms) {   Motor.speed(MOTOR1, -spd);
  Motor.speed(MOTOR2, spd);
  delay(ms);
stopCar();
}
void escape() {   stopCar();
delay(120);
  Motor.speed(MOTOR1, -SPD_BACK);
Motor.speed(MOTOR2, -SPD_BACK);
  delay(BACK_MS);
stopCar();
delay(150);
  if (turnFlip == 0) turnR(SPD_TURN, TURN_MS);
else               turnL(SPD_TURN, TURN_MS);
  turnFlip = 1 - turnFlip;
  delay(150);
}
void setup() {
  Serial.begin(9600);
pinMode(TRIG, OUTPUT);
pinMode(ECHO, INPUT);
pinMode(LED, OUTPUT);
digitalWrite(LED, LOW);
  Motor.begin(ADDR);
  stopCar();
}
void loop() {
  long d = getDistFilt();
Serial.print("dist=");
  Serial.print(d);
  Serial.print("cm  ");
  if (d > SAFE_DIST) {     fwd(SPD_NORMAL);
digitalWrite(LED, LOW);
blockedSince = 0;
    Serial.println("NORMAL");
} else if (d > WARN_DIST) {
    fwd(SPD_SLOW);
    if (millis() - lastBlink > 300) {
      blinkOn = !blinkOn;
      digitalWrite(LED, blinkOn ? HIGH : LOW);
      lastBlink = millis();
    }
    blockedSince = 0;
    Serial.println("SLOW");
  } else {     stopCar();
    digitalWrite(LED, HIGH);
    if (blockedSince == 0) blockedSince =
millis();
    if (millis() - blockedSince >= BLOCK_MS) {       Serial.println("BLOCKED -> BACK+TURN");
      escape();
      blockedSince = millis();
    } else {
      Serial.println("STOP");
    }
  }   delay(100);
}