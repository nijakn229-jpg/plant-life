#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Simulated DHT11
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Sensor pins
#define SOIL_PIN A0
#define PH_PIN A1 // Simulated

// Thresholds
const int soilThreshold = 400;
const float tempThreshold = 35.0;
const float humidityThreshold = 30.0;
const float phLow = 5.5;
const float phHigh = 7.5;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  pinMode(SOIL_PIN, INPUT);
  pinMode(PH_PIN, INPUT);
  randomSeed(analogRead(A2)); // Random seed for simulated values

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  delay(2000);
}

void loop() {
  // Read real soil moisture
  int soilValue = analogRead(SOIL_PIN);

  // Simulated values
  float temp = random(250, 400) / 10.0;      // 25.0 - 40.0 °C
  float humidity = random(200, 600) / 10.0;  // 20.0 - 60.0 %
  float phValue = random(40, 90) / 10.0;     // 4.0 - 9.0

  // Serial Output
  Serial.println("==== Sensor Readings ====");
  Serial.print("Soil Moisture: "); Serial.println(soilValue);
  Serial.print("Temperature: "); Serial.print(temp); Serial.println(" °C");
  Serial.print("Humidity: "); Serial.print(humidity); Serial.println(" %");
  Serial.print("pH: "); Serial.println(phValue);
  Serial.println("=========================");

  // 1️⃣ Display Temperature & Humidity
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: "); lcd.print(temp); lcd.print("C");
  lcd.setCursor(0, 1);
  lcd.print("Humidity: "); lcd.print(humidity); lcd.print("%");
  delay(3000);

  // 2️⃣ Display Soil Moisture & pH
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Soil: "); lcd.print(soilValue);
  lcd.setCursor(0, 1);
  lcd.print("pH: "); lcd.print(phValue);
  delay(3000);

  // 3️⃣ Display Plant Health Status
  lcd.clear();
  lcd.setCursor(0, 0);
  if (soilValue < soilThreshold) {
    lcd.print("Plant Healthy :)");
  } else {
    lcd.print("Plant Unhealthy");
    lcd.setCursor(0, 1);
    lcd.print("Soil too dry!");
  }
  delay(3000);

  // 🔁 Then loop again for next reading
}
