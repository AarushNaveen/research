#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

Adafruit_BNO055 bno = Adafruit_BNO055(55);

// Set your local magnetic declination here (degrees).
// Example: +5.3 for 5.3° east, -2.1 for 2.1° west.
// If you don't know it yet, leave as 0.0 and I can help look it up.
float magneticDeclination = 0.0;

String compassPoint(float degrees) {
  // Return a simple compass point (N, NNE, NE, etc.)
  const char* points[] = {"N","NNE","NE","ENE","E","ESE","SE","SSE",
                          "S","SSW","SW","WSW","W","WNW","NW","NNW"};
  int idx = (int)floor((degrees + 11.25) / 22.5) & 15;
  return String(points[idx]);
}

void setup() {
  Serial.begin(115200);
  if (!bno.begin()) {
    Serial.println("No BNO055 detected - check wiring");
    while (1);
  }

  // Ensure we are in fusion mode (gives tilt-compensated heading)
  bno.setMode(OPERATION_MODE_COMPASS);
  delay(1000);
  bno.setExtCrystalUse(true);
  Serial.println("BNO055 initialized");
}

void loop() {
  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
  float heading = euler.x(); // heading/heading = yaw (in degrees)

  // Some library versions may return -180..+180; normalize to 0..360
  while (heading < 0) heading += 360.0;
  while (heading >= 360.0) heading -= 360.0;

  // Apply magnetic declination to get true heading (if you have declination)
  float trueHeading = heading + magneticDeclination;
  while (trueHeading < 0) trueHeading += 360.0;
  while (trueHeading >= 360.0) trueHeading -= 360.0;

  Serial.print("Magnetic heading: ");
  Serial.print(heading, 2);
  Serial.print("°  |  True heading: ");
  Serial.print(trueHeading, 2);
  Serial.print("°  |  Dir: ");
  Serial.println(compassPoint(trueHeading));

  delay(200);
}
