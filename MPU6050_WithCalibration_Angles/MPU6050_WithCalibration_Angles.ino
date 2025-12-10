#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
float Ax;
float Ay;
float Az;
 
// If You want Calibrated results, you must rotate
// your board to all possible orientations, and 
// record your velues of xMax, xMin, yMax, yMin
// zMax, zMin. I show you how to do that in LESSON
// 79 on my youtube channel. Put in your values and then
// uncomment the code below. Don't use my values, you have
// to measure your own for it to work.
  float xMax= 1.02;
  float xMin= -.99;
  float yMax= 1.00;
  float yMin= -1.00;
  float zMax= 1.03 ;
  float zMin= -1.01;
  float xOffset = (xMax+xMin)/2;
  float yOffset = (yMax+yMin)/2;
  float zOffset = (zMax+zMin)/2;
 
 float xScale = 2/(xMax -xMin);
 float yScale = 2/(yMax - yMin);
 float zScale = 2/(zMax -zMin);

 float pitch, roll;
 float pi = 3.1415;
 
Adafruit_MPU6050 mpu;
 
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  mpu.begin();
  Serial.println("MPU6050 Started!");
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
 
 
}
 
void loop() {
  // put your main code here, to run repeatedly:
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  Ax=a.acceleration.x/9.81;
  Ay=a.acceleration.y/9.81;
  Az=a.acceleration.z/9.81;
 
//Uncomment these lines of code to do the callibration
//This will only work if you have measured your max
//and min values, and put them in at the top of the code

   Ax = xScale*(Ax-xOffset);
   Ay = yScale*(Ay-yOffset);
   Az = zScale*(Az-zOffset);
 
  //pitch =atan2(Ay,Az)*180/pi;
  //roll = atan2(Ax,Az)*180/pi;

  pitch =atan2(Ay,sqrt(Az*Az+Ax*Ax))*180/pi;
  roll = atan2(Ax,sqrt(Az*Az+Ay*Ay))*180/pi;

  /*
  Serial.print("Ax:");
  Serial.print(Ax);
  Serial.print(',');
  Serial.print("Ay:");
  Serial.print(Ay);
  Serial.print(',');
    Serial.print("Az:");
  Serial.print(Az);
  Serial.print(',');
 Serial.print("UL:");
 Serial.print(1);
 Serial.print(',');
 Serial.print("LL:");
 Serial.println(-1);*/
 Serial.print("Pitch:");
 Serial.print(pitch);
 Serial.print(",");
 Serial.print("Roll:");
 Serial.print(roll);
  Serial.print(',');
 Serial.print("UL:");
 Serial.print(90);
 Serial.print(',');
 Serial.print("LL:");
 Serial.println(-90);

 
  delay(50);
  
}