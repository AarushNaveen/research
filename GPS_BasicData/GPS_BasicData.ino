#include <TinyGPSPlus.h>
#include <SoftwareSerial.h>

// Create GPS and serial objects
TinyGPSPlus gps;

// Change RX/TX pins as per your wiring
// GPS TX -> Arduino RX (pin 4)
// GPS RX -> Arduino TX (pin 3)
SoftwareSerial gpsSerial(4, 3);

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600); // Most NEO-8M modules use 9600 baud
  Serial.println("NEO-8M GPS Data Display");
  Serial.println("------------------------");
}

void loop() {
  // Feed GPS data into the TinyGPS++ library
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  // Print info only when new data is available
  if (gps.location.isUpdated()) {
    Serial.println("------ GPS Data ------");

    // Latitude & Longitude
    Serial.print("Latitude:  ");
    Serial.println(gps.location.lat(), 6);
    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);

    // Date
    if (gps.date.isValid()) {
      Serial.print("Date: ");
      Serial.print(gps.date.day());
      Serial.print("/");
      Serial.print(gps.date.month());
      Serial.print("/");
      Serial.println(gps.date.year());
    } else {
      Serial.println("Date: INVALID");
    }

    // Time (UTC)
    if (gps.time.isValid()) {
      Serial.print("Time (UTC): ");
      if (gps.time.hour() < 10) Serial.print("0");
      Serial.print(gps.time.hour());
      Serial.print(":");
      if (gps.time.minute() < 10) Serial.print("0");
      Serial.print(gps.time.minute());
      Serial.print(":");
      if (gps.time.second() < 10) Serial.print("0");
      Serial.println(gps.time.second());
    } else {
      Serial.println("Time: INVALID");
    }

    // Number of Satellites
    if (gps.satellites.isValid()) {
      Serial.print("Satellites: ");
      Serial.println(gps.satellites.value());
    } else {
      Serial.println("Satellites: INVALID");
    }

    Serial.println("----------------------\n");
  }
}