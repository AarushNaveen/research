#include <Wire.h>
#include <I2Cdev.h>
#include <MPU6050.h>

MPU6050 mpu;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpu.initialize();

 /* if (mpu.testConnection()) {
    Serial.println("MPU6050 connection successful.");
  } else {
    Serial.println("MPU6050 connection failed.");
    while (1); // Stop
  }*/
  delay(1000);
}

void loop() {
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  // Convert raw values to g (if needed, divide by 16384.0)
  float accelX = ax;
  float accelY = ay;
  float accelZ = az;

  // Calculate pitch and roll in degrees
  float pitch = atan2(accelY, sqrt(accelX * accelX + accelZ * accelZ)) * 180.0 / PI;
  float roll  = atan2(-accelX, accelZ) * 180.0 / PI;

  Serial.print("Pitch: ");
  Serial.print(pitch, 2);
  Serial.print(" | Roll: ");
  Serial.print(roll, 2);
  Serial.println(" ");

  delay(500);
}