#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

#define BUZZER_PIN 25
#define MOTOR_PIN 26

int16_t ax, ay, az;
float vibration;
float threshold = 1.30;

bool motorRunning = false;
unsigned long motorStartTime = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(MOTOR_PIN, LOW);

  Serial.println("Initializing MPU6050...");

  mpu.initialize();

  if (mpu.testConnection()) {
    Serial.println("MPU6050 Connected Successfully");
  } else {
    Serial.println("MPU6050 Connection Failed");
    while (1);
  }

  Serial.println("System Ready");
}

void loop() {

  // Read acceleration
  mpu.getAcceleration(&ax, &ay, &az);

  float ax_g = ax / 16384.0;
  float ay_g = ay / 16384.0;
  float az_g = az / 16384.0;

  vibration = sqrt(ax_g * ax_g + ay_g * ay_g + az_g * az_g);

  // For Graph (Serial Plotter)
  Serial.println(vibration);

  // If vibration crosses threshold
  if (vibration > threshold && !motorRunning) {

    Serial.println("Vibration Detected!");
    Serial.println("Motor ON");

    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(MOTOR_PIN, HIGH);

    motorRunning = true;
    motorStartTime = millis();
  }

  // Turn motor OFF after 5 seconds
  if (motorRunning && millis() - motorStartTime >= 5000) {

    digitalWrite(MOTOR_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    Serial.println("Motor OFF (5 seconds completed)");

    motorRunning = false;
   }

  delay(100);
}
