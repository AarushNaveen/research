#include <Wire.h>
#include <QMC5883LCompass.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- OLED Setup ---
/*#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);*/

// --- Compass ---
QMC5883LCompass compass;

// --- Calibration Values ---
int16_t xMin = 32767, xMax = -32768;
int16_t yMin = 32767, yMax = -32768;
int16_t zMin = 32767, zMax = -32768;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // --- Initialize OLED ---
  /*if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 init failed!"));
    while (1);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("QMC5883L + OLED"));
  display.println(F("Initializing..."));
  display.display();*/

  // --- Initialize Compass ---
  compass.init();
  delay(1000);

  /*display.clearDisplay();
  display.setCursor(0, 0);
  display.println(F("Rotate sensor"));
  display.println(F("for calibration"));
  display.display();*/
  delay(1500);
}

void loop() {
  compass.read();

  int x = compass.getX();
  int y = compass.getY();
  int z = compass.getZ();

  // --- Update min/max values ---
  if (x < xMin) xMin = x;
  if (x > xMax) xMax = x;
  if (y < yMin) yMin = y;
  if (y > yMax) yMax = y;
  if (z < zMin) zMin = z;
  if (z > zMax) zMax = z;

  // --- Calculate bearing (no scaling to save memory) ---
  float bearing = atan2((float)y, (float)x) * 180.0 / PI;
  if (bearing < 0) bearing += 360.0;


  Serial.println(bearing);
  
  // --- Display ---
  /*display.clearDisplay();
  display.setCursor(0, 0);
  display.print(F("Bear: "));
  display.print(bearing, 1);
  display.println(F(" deg"));

  display.print(F("Xmn:")); display.print(xMin);
  display.print(F(" Xmx:")); display.println(xMax);
  display.print(F("Ymn:")); display.print(yMin);
  display.print(F(" Ymx:")); display.println(yMax);
  display.print(F("Zmn:")); display.print(zMin);
  display.print(F(" Zmx:")); display.println(zMax);

  display.display();*/

  delay(300);
}
