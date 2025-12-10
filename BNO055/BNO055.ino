#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

Adafruit_BNO055 bno = Adafruit_BNO055(55);

void setup() {
  Serial.begin(115200);
  if (!bno.begin()) {
    Serial.println("No BNO055 detected ... check wiring!");
    while (1);
  }
  delay(1000);
  bno.setExtCrystalUse(true);
}

void loop() {
  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
  
  Serial.print("Yaw: ");
  Serial.print(euler.x());
  Serial.print(" | Pitch: ");
  Serial.print(euler.y());
  Serial.print(" | Roll: ");
  Serial.println(euler.z());
  
  delay(1000);
}