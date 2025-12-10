#include <Wire.h>

/////////////////////
// I2C Addresses
/////////////////////
#define MPU6050_ADDR 0x68
#define QMC5883_ADDR 0x0D

/////////////////////
// MPU raw data
/////////////////////
int16_t ax, ay, az;
int16_t gx, gy, gz;

/////////////////////
// QMC raw data
/////////////////////
int16_t mx, my, mz;

/////////////////////
// Scales
/////////////////////
// MPU6050 gyro @ ±250 dps → 131 LSB per dps
const float GYRO_SENS = 131.0;
//const float RAD_TO_DEG = 57.2957795;

/////////////////////
// Kalman filter state for heading
/////////////////////
// Classic 1D angle Kalman filter (like for tilt)
float kalman_angle = 0.0f;   // filtered heading (deg)
float kalman_bias  = 0.0f;   // gyro bias estimate
float P[2][2] = { {0,0}, {0,0} };  // error covariance

// Tunable Kalman params
float Q_angle = 0.03f;   // process noise (angle)
float Q_bias  = 0.003f;  // process noise (bias)
float R_meas  = 0.5f;    // measurement noise (magnetometer)

unsigned long lastTime;

/////////////////////
// OPTIONAL: magnetometer soft-iron/hard-iron offsets
// You should calibrate these for your board!
// For now we keep them 0.
/////////////////////
float mag_offset_x = 0.0f;
float mag_offset_y = 0.0f;
float mag_offset_z = 0.0f;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  initMPU6050();
  initQMC5883();

  delay(100);

  lastTime = millis();
}

void loop() {
  // time step
  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0f;
  lastTime = now;

  // 1. Read sensors
  readMPU6050();
  readQMC5883();

  // 2. Get pitch and roll from accelerometer (in rad)
  float pitch, roll;
  computePitchRoll(&pitch, &roll);

  // 3. Tilt-compensate magnetometer and get heading (deg 0–360)
  float magHeading = computeTiltCompensatedHeading(pitch, roll);

  // 4. Gyro yaw rate in deg/s (MPU6050 Z axis)
  //    Change sign here if your board is oriented differently
  float gyroZ = (float)gz / GYRO_SENS;  // deg/s

  // 5. Run Kalman filter to fuse gyro + mag heading
  float fusedHeading = kalmanUpdate(magHeading, gyroZ, dt);

  // 6. Make heading 0–360 for display
  float heading360 = fusedHeading - 1.1;
  if (heading360 < 0) heading360 += 360.0f;
  if (heading360 >= 360.0f) heading360 -= 360.0f;

  Serial.print("Mag heading: ");
  Serial.print(magHeading, 1);
  Serial.print("  Kalman heading: ");
  Serial.println(heading360, 1);

  delay(50);
}

// ========== INIT FUNCTIONS ==========

void initMPU6050() {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x6B);     // PWR_MGMT_1
  Wire.write(0);        // wake up
  Wire.endTransmission(true);

  // set gyro range ±250 dps (default)
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x1B);     // GYRO_CONFIG
  Wire.write(0x00);
  Wire.endTransmission(true);

  // set accel range ±2g (default)
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x1C);     // ACCEL_CONFIG
  Wire.write(0x00);
  Wire.endTransmission(true);
}

void initQMC5883() {
  // Set reset period register
  Wire.beginTransmission(QMC5883_ADDR);
  Wire.write(0x0B);
  Wire.write(0x01);
  Wire.endTransmission();

  // Control register:
  // OSR = 512, RNG = 8G, ODR = 200Hz, MODE = continuous
  Wire.beginTransmission(QMC5883_ADDR);
  Wire.write(0x09);
  Wire.write(0x1D);
  Wire.endTransmission();
}

// ========== SENSOR READS ==========

void readMPU6050() {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B); // starting register ACCEL_XOUT_H
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050_ADDR, 14, true);

  ax = Wire.read() << 8 | Wire.read();
  ay = Wire.read() << 8 | Wire.read();
  az = Wire.read() << 8 | Wire.read();
  int16_t temp = Wire.read() << 8 | Wire.read();
  gx = Wire.read() << 8 | Wire.read();
  gy = Wire.read() << 8 | Wire.read();
  gz = Wire.read() << 8 | Wire.read();
}

void readQMC5883() {
  Wire.beginTransmission(QMC5883_ADDR);
  Wire.write(0x00); // data output X LSB register
  Wire.endTransmission(false);
  Wire.requestFrom(QMC5883_ADDR, 6);
  if (Wire.available() == 6) {
    int16_t x = Wire.read() | (Wire.read() << 8);
    int16_t y = Wire.read() | (Wire.read() << 8);
    int16_t z = Wire.read() | (Wire.read() << 8);

    mx = x;
    my = y;
    mz = z;
  }
}

// ========== MATH HELPERS ==========

void computePitchRoll(float *pitch, float *roll) {
  // ax, ay, az are raw; convert to g if you like, but ratios are enough
  float axf = (float)ax;
  float ayf = (float)ay;
  float azf = (float)az;

  // pitch: rotation around X-axis
  *pitch = atan2f(-axf, sqrtf(ayf * ayf + azf * azf));
  // roll: rotation around Y-axis
  *roll  = atan2f(ayf, azf);
}

// Tilt-compensated heading
float computeTiltCompensatedHeading(float pitch, float roll) {
  // apply offset (if you have calib)
  float mx_c = (float)mx - mag_offset_x;
  float my_c = (float)my - mag_offset_y;
  float mz_c = (float)mz - mag_offset_z;

  // Convert pitch/roll to cos/sin once
  float cosPitch = cosf(pitch);
  float sinPitch = sinf(pitch);
  float cosRoll  = cosf(roll);
  float sinRoll  = sinf(roll);

  // Tilt compensation (see AN4248 style)
  float Xh = mx_c * cosPitch + mz_c * sinPitch;
  float Yh = mx_c * sinRoll * sinPitch + my_c * cosRoll - mz_c * sinRoll * cosPitch;

  float heading = atan2f(Yh, Xh) * RAD_TO_DEG;
  if (heading < 0) heading += 360.0f;
  return heading;
}

// ========== KALMAN FILTER FOR HEADING ==========
// measurement: magnetometer heading (deg, 0–360)
// rate: gyroZ deg/s
// dt: seconds
float kalmanUpdate(float measHeading, float rate, float dt) {
  // 1) PREDICT
  // unwrap before prediction to avoid big jumps
  float angle = kalman_angle;

  // integrate gyro
  angle += (rate - kalman_bias) * dt;

  // update covariance
  P[0][0] += dt * (dt*P[1][1] - P[0][1] - P[1][0] + Q_angle);
  P[0][1] -= dt * P[1][1];
  P[1][0] -= dt * P[1][1];
  P[1][1] += Q_bias * dt;

  // 2) MEASUREMENT UPDATE
  // We must handle wrap-around between angle (predicted) and measHeading
  float y = angleDifference(measHeading, angle);   // innovation

  float S = P[0][0] + R_meas;
  float K0 = P[0][0] / S;
  float K1 = P[1][0] / S;

  angle += K0 * y;
  kalman_bias += K1 * y;

  // update covariance
  float P00_temp = P[0][0];
  float P01_temp = P[0][1];

  P[0][0] -= K0 * P00_temp;
  P[0][1] -= K0 * P01_temp;
  P[1][0] -= K1 * P00_temp;
  P[1][1] -= K1 * P01_temp;

  // store
  kalman_angle = angle;

  return kalman_angle;
}

// helper: smallest signed difference between two headings (deg)
float angleDifference(float target, float source) {
  float diff = target - source;
  while (diff > 180.0f) diff -= 360.0f;
  while (diff < -180.0f) diff += 360.0f;
  return diff;
}
