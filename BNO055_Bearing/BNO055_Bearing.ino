#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

// Create BNO055 object
Adafruit_BNO055 bno = Adafruit_BNO055(55);

void setup() {
  Serial.begin(115200);
  Serial.println("BNO055 Raw Data + Bearing Example");

  // Initialize the sensor
  if (!bno.begin()) {
    Serial.println("BNO055 not detected. Check wiring or I2C address!");
    while (1);
  }

  delay(1000);
  bno.setExtCrystalUse(true);
}

void loop() {
  // --- Get raw sensor data ---
  sensors_event_t accel, mag, gyro, gravity, linearAccel;
  bno.getEvent(&accel, Adafruit_BNO055::VECTOR_ACCELEROMETER);
  bno.getEvent(&mag, Adafruit_BNO055::VECTOR_MAGNETOMETER);
  bno.getEvent(&gyro, Adafruit_BNO055::VECTOR_GYROSCOPE);

  // --- Get orientation data ---
  sensors_event_t orientationData;
  bno.getEvent(&orientationData, Adafruit_BNO055::VECTOR_EULER);

  float heading = orientationData.orientation.x; // Yaw (0-360)
  float roll = orientationData.orientation.z;
  float pitch = orientationData.orientation.y;

  // --- Bearing calculation (same as heading for horizontal orientation) ---
  float bearing = heading;  // BNO055 heading already gives bearing

  // --- Print all values ---
  Serial.println(F("---- Raw Sensor Values ----"));
  Serial.print("Accel (m/s^2): ");
  Serial.print(accel.acceleration.x, 2); Serial.print(", ");
  Serial.print(accel.acceleration.y, 2); Serial.print(", ");
  Serial.println(accel.acceleration.z, 2);

  Serial.print("Gyro (rad/s):  ");
  Serial.print(gyro.gyro.x, 2); Serial.print(", ");
  Serial.print(gyro.gyro.y, 2); Serial.print(", ");
  Serial.println(gyro.gyro.z, 2);

  Serial.print("Mag (uT):      ");
  Serial.print(mag.magnetic.x, 2); Serial.print(", ");
  Serial.print(mag.magnetic.y, 2); Serial.print(", ");
  Serial.println(mag.magnetic.z, 2);

  Serial.println(F("---- Orientation ----"));
  Serial.print("Heading: "); Serial.print(heading, 2);
  Serial.print(" | Pitch: "); Serial.print(pitch, 2);
  Serial.print(" | Roll: "); Serial.println(roll, 2);

  Serial.print("Bearing (deg): ");
  Serial.println(bearing, 2);
  Serial.println();

  delay(500);
}