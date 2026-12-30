#include <Stepper.h>
#include <Servo.h>

#define IR_PIN 5
#define PROXI_PIN 6
#define SERVO_PIN 7
#define BUZZER 12
#define MOISTURE_PIN A0

const int stepsPerRevolution = 2048;
Stepper motor(stepsPerRevolution, 8, 10, 9, 11);
Servo servo1;

const int IR_DETECTED = LOW;
const int METAL_DETECTED = HIGH;
const int WET_THRESHOLD = 20;
const int SERVO_OPEN = 180;
const int SERVO_CLOSE = 70;

void setup() {
  Serial.begin(9600);
  pinMode(IR_PIN, INPUT);
  pinMode(PROXI_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  servo1.attach(SERVO_PIN);
  servo1.write(SERVO_CLOSE);
  motor.setSpeed(10);
  Serial.println("SMART WASTE SEGREGATION READY");
}

int readMoisture() {
  long total = 0;
  for (int i = 0; i < 5; i++) {
    total += analogRead(MOISTURE_PIN);
    delay(50);
  }
  int raw = total / 5;
  int percentage = map(raw, 485, 1023, 100, 0);
  percentage = constrain(percentage, 0, 100);
  Serial.print("Moisture raw: ");
  Serial.print(raw);
  Serial.print(" | Moisture: ");
  Serial.print(percentage);
  Serial.println("%");
  return percentage;
}

void openLid() {
  servo1.write(SERVO_OPEN);
  delay(1000);
  servo1.write(SERVO_CLOSE);
  delay(1000);
}

void rotateForward(int degrees) {
  int steps = (long)stepsPerRevolution * degrees / 360;
  motor.step(steps);
}

void rotateBackward(int degrees) {
  int steps = (long)stepsPerRevolution * degrees / 360;
  motor.step(-steps);
}

void sortMetal() {
  Serial.println("METAL WASTE DETECTED");
  tone(BUZZER, 1000, 500);
  rotateForward(240);
  openLid();
  rotateBackward(240);
}

void sortWet() {
  Serial.println("WET WASTE DETECTED");
  tone(BUZZER, 1200, 500);
  rotateForward(120);
  openLid();
  rotateBackward(120);
}

void sortDry() {
  Serial.println("DRY WASTE DETECTED");
  tone(BUZZER, 800, 500);
  openLid();
}

void loop() {
  int ir = digitalRead(IR_PIN);
  int proxi = digitalRead(PROXI_PIN);
  Serial.print("IR = ");
  Serial.print(ir);
  Serial.print(" | Proximity = ");
  Serial.println(proxi);

  if (ir == IR_DETECTED) {
    Serial.println("Waste detected");
    delay(300);
    proxi = digitalRead(PROXI_PIN);

    if (proxi == METAL_DETECTED) {
      sortMetal();
    } else {
      int moisture = readMoisture();
      if (moisture > WET_THRESHOLD) {
        sortWet();
      } else {
        sortDry();
      }
    }

    Serial.println("Remove waste");
    while (digitalRead(IR_PIN) == IR_DETECTED) {
      delay(100);
    }
    Serial.println("Ready for next waste");
    delay(500);
  } else {
    Serial.println("Waiting for waste");
    delay(500);
  }
}
