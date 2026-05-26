// =====================================================
// SMART FAN CONTROL USING:
// 1. TEMPERATURE THRESHOLD
// 2. HUMIDITY THRESHOLD
// 3. VOICE COMMANDS
// =====================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <SoftwareSerial.h>

// ---------------- DHT SETTINGS ----------------
#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// ---------------- FAN PIN ----------------
#define FAN 8

// ---------------- BLUETOOTH ----------------
SoftwareSerial BT(10, 11); // RX, TX

// ---------------- LCD ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- VARIABLES ----------------
String command = "";

// Threshold values
float tempThreshold = 30.0;
float humThreshold  = 70.0;

void setup() {

  Serial.begin(9600);
  BT.begin(9600);

  dht.begin();

  pinMode(FAN, OUTPUT);
  digitalWrite(FAN, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART FAN");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM");

  delay(2000);
  lcd.clear();
}

void loop() {

  // ---------------- SENSOR VALUES ----------------
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  // ---------------- LCD DISPLAY ----------------
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp);
  lcd.print((char)223);
  lcd.print("C ");

  lcd.setCursor(9, 0);
  lcd.print("H:");
  lcd.print(hum);
  lcd.print("%");

  // ---------------- AUTO CONTROL ----------------
  // Fan ON if:
  // Temperature > 30C
  // OR
  // Humidity > 70%

  if (temp > tempThreshold || hum > humThreshold) {

    digitalWrite(FAN, HIGH);

    lcd.setCursor(0, 1);
    lcd.print("Fan:AUTO ON ");
  }
  else {

    digitalWrite(FAN, LOW);

    lcd.setCursor(0, 1);
    lcd.print("Fan:AUTO OFF");
  }

  // ---------------- BLUETOOTH COMMAND ----------------
  while (BT.available()) {

    char c = BT.read();

    if (c == '\n') {
      break;
    }

    command += c;
  }

  command.toLowerCase();

  // ---------------- FAN ON ----------------
  if (command.indexOf("fan on") >= 0) {

    digitalWrite(FAN, HIGH);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("VOICE CONTROL");

    lcd.setCursor(0, 1);
    lcd.print("FAN ON");

    delay(2000);

    command = "";
    lcd.clear();
  }

  // ---------------- FAN OFF ----------------
  else if (command.indexOf("fan off") >= 0) {

    digitalWrite(FAN, LOW);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("VOICE CONTROL");

    lcd.setCursor(0, 1);
    lcd.print("FAN OFF");

    delay(2000);

    command = "";
    lcd.clear();
  }

  delay(1000);
}