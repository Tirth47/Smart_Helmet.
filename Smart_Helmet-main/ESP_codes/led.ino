#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;
bool accidentSent = false;

// ===== Setup =====
void setup() {
  Serial.begin(115200);

  Wire.begin(D2, D1);  // SDA, SCL
  mpu.initialize();

  delay(1000);  // important for ESP8266

  Serial.println("MPU6050 initialized");

  Serial.println("MPU6050 ready");

  pinMode(D7, OUTPUT);
}

// ===== Loop =====
void loop() {
  int16_t ax, ay, az;
  int16_t gx, gy, gz;

  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Convert to G-force approx
  float acc = sqrt(ax * ax + ay * ay + az * az) / 16384.0;

  Serial.println(acc);

  // ===== Accident Logic =====
  if (acc > 2.0 && !accidentSent) {
    Serial.println("🚨 ACCIDENT DETECTED!");
    for (int i = 0; i < 30; i++) {
      digitalWrite(D7, HIGH);
      delay(100);
      digitalWrite(D7, LOW);
      delay(100);
    }
    // accidentSent = true;
  }

  delay(500);
}