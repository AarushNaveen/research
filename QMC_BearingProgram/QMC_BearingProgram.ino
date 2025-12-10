#include <Wire.h>
#include <QMC5883LCompass.h>

QMC5883LCompass compass;

// Variables to store min and max values for calibration
int16_t xMin = 32767, xMax = -32768;
int16_t yMin = 32767, yMax = -32768;
int16_t zMin = 32767, zMax = -32768;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  compass.init();

  Serial.println("QMC5883L Calibration Started");
  Serial.println("Rotate the sensor slowly in all directions for ~30 seconds...");
  delay(2000);
}

void loop() {
  compass.read();

  int x = compass.getX();
  int y = compass.getY();
  int z = compass.getZ();

  // --- Step 1: Find min/max for each axis ---
  if (x < xMin) xMin = x;
  if (x > xMax) xMax = x;

  if (y < yMin) yMin = y;
  if (y > yMax) yMax = y;

  if (z < zMin) zMin = z;
  if (z > zMax) zMax = z;

  // --- Step 2: Compute calibrated (scaled) values ---
  float xOffset = (xMax + xMin) / 2.0;
  float yOffset = (yMax + yMin) / 2.0;
  float zOffset = (zMax + zMin) / 2.0;

  float xScale = (xMax - xMin) / 2.0;
  float yScale = (yMax - yMin) / 2.0;
  float zScale = (zMax - zMin) / 2.0;

  float avgScale = (xScale + yScale + zScale) / 3.0;

  float xScaled = (x - xOffset) / avgScale;
  float yScaled = (y - yOffset) / avgScale;
  float zScaled = (z - zOffset) / avgScale;

  // --- Step 3: Calculate Bearing (in degrees) ---
  float bearing = atan2(yScaled, xScaled) * (180.0 / PI);
  if (bearing < 0) bearing += 360.0;

  // --- Step 4: Display results ---
  Serial.print("X: "); Serial.print(x);
  Serial.print("  Y: "); Serial.print(y);
  Serial.print("  Z: "); Serial.print(z);
  Serial.print("  |  Bearing: "); Serial.print(bearing, 2);
  Serial.print(" deg");

  Serial.print("  |  Xmin: "); Serial.print(xMin);
  Serial.print(" Xmax: "); Serial.print(xMax);
  Serial.print("  Ymin: "); Serial.print(yMin);
  Serial.print(" Ymax: "); Serial.print(yMax);
  Serial.print("  Zmin: "); Serial.print(zMin);
  Serial.print(" Zmax: "); Serial.println(zMax);

  delay(200);
}
