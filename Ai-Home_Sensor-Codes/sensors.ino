/*
  ESP8266 (ESP-12E) Sensor & Automation Hub + I2C LCD
  ------------------------------------------
  - Reads DHT11, flame sensor, soil moisture, MQ2 gas sensor
  - Displays live readings on a 16x2 I2C LCD
  - Prints MQ2 debug info to Serial Monitor once per second
  - Runs LOCAL automation (works even with no WiFi / no ESP32-S3 / no internet):
      flame OR gas detected -> buzzer ON
      gas detected           -> fan ON
      soil too dry           -> pump ON (auto-watering), turns off when moist again
  - Talks to the ESP32-S3 over hardware Serial (TX/RX):
      * Sends a status line once per second
      * Listens for PUMP_ON / PUMP_OFF commands

  WIRING (ESP-12E bare module GPIO numbers):
    DHT11 data        -> GPIO4
    Flame sensor      -> GPIO5
    Buzzer            -> GPIO13
    Pump relay IN      -> GPIO16
    Soil moisture      -> A0
    MQ2 gas sensor DO  -> GPIO0
    Fan relay IN       -> GPIO2
    LCD SDA            -> GPIO12
    LCD SCL            -> GPIO14
    UART to S3          -> GPIO1 (TX) / GPIO3 (RX)
    Common GND          -> shared with ESP32-S3 GND

  LIBRARIES NEEDED:
    - "DHT sensor library" by Adafruit (+ "Adafruit Unified Sensor")
    - "LiquidCrystal I2C" by Frank de Brabander
*/

#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- Pin definitions ----------
#define DHTPIN      4
#define DHTTYPE     DHT11
#define FLAME_PIN   5
#define BUZZER_PIN  13
#define PUMP_PIN    16
#define SOIL_PIN    A0
#define MQ2_PIN     0
#define FAN_PIN     2
#define LCD_SDA     12
#define LCD_SCL     14

// ---------- Behavior tuning ----------
#define ACTIVE_LOW_RELAY   true
#define SOIL_DRY_THRESHOLD 500
#define SOIL_WET_THRESHOLD 400
#define LCD_ADDR           0x27
#define LCD_COLS           16
#define LCD_ROWS           2

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

bool pumpOn = false;
bool autoWatering = false;
unsigned long lastStatusTime = 0;
unsigned long lastDhtReadTime = 0;
unsigned long lastLcdUpdateTime = 0;
unsigned long lastLcdSwitchTime = 0;
unsigned long lastGasDebugTime = 0;
int lcdPage = 0;
float lastTemp = NAN;
float lastHum = NAN;

String inputBuffer = "";

void setPump(bool on) {
  pumpOn = on;
  bool level = ACTIVE_LOW_RELAY ? !on : on;
  digitalWrite(PUMP_PIN, level ? HIGH : LOW);
}

void setFan(bool on) {
  bool level = ACTIVE_LOW_RELAY ? !on : on;
  digitalWrite(FAN_PIN, level ? HIGH : LOW);
}

void setup() {
  Serial.begin(9600);

  pinMode(FLAME_PIN, INPUT);
  pinMode(MQ2_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  setPump(false);
  setFan(false);

  dht.begin();

  Wire.begin(LCD_SDA, LCD_SCL);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Sensor Hub");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1000);
  lcd.clear();
}

void updateLcd(bool flameDetected, bool gasDetected, int soilRaw) {
  if (millis() - lastLcdSwitchTime > 3000) {
    lcdPage = (lcdPage + 1) % 2;
    lastLcdSwitchTime = millis();
    lcd.clear();
  }

  lcd.setCursor(0, 0);
  if (lcdPage == 0) {
    lcd.print("Temp:");
    lcd.print(isnan(lastTemp) ? -1 : lastTemp, 1);
    lcd.print((char)223);
    lcd.print("C");
    lcd.setCursor(0, 1);
    lcd.print("Hum:");
    lcd.print(isnan(lastHum) ? -1 : lastHum, 1);
    lcd.print("%");
  } else {
    lcd.print("Soil:");
    lcd.print(soilRaw);
    lcd.print(" P:");
    lcd.print(pumpOn ? "ON" : "OFF");
    lcd.setCursor(0, 1);
    lcd.print("Flame:");
    lcd.print(flameDetected ? "Y" : "N");
    lcd.print(" Gas:");
    lcd.print(gasDetected ? "Y" : "N");
  }
}

void loop() {
  bool flameDetected = (digitalRead(FLAME_PIN) == LOW);
  bool gasDetected     = (digitalRead(MQ2_PIN) == LOW);
  int soilRaw = analogRead(SOIL_PIN);

  if (millis() - lastDhtReadTime > 2000) {
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    if (!isnan(h)) lastHum = h;
    if (!isnan(t)) lastTemp = t;
    lastDhtReadTime = millis();
  }

  digitalWrite(BUZZER_PIN, (flameDetected || gasDetected) ? HIGH : LOW);
  setFan(gasDetected);

  if (!pumpOn && soilRaw > SOIL_DRY_THRESHOLD) {
    setPump(true);
    autoWatering = true;
  } else if (pumpOn && autoWatering && soilRaw < SOIL_WET_THRESHOLD) {
    setPump(false);
    autoWatering = false;
  }

  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      inputBuffer.trim();
      if (inputBuffer == "PUMP_ON") {
        setPump(true);
        autoWatering = false;
      } else if (inputBuffer == "PUMP_OFF") {
        setPump(false);
        autoWatering = false;
      }
      inputBuffer = "";
    } else {
      inputBuffer += c;
    }
  }

  if (millis() - lastLcdUpdateTime > 500) {
    updateLcd(flameDetected, gasDetected, soilRaw);
    lastLcdUpdateTime = millis();
  }

  if (millis() - lastGasDebugTime > 1000) {
    lastGasDebugTime = millis();
    Serial.print("[DEBUG] MQ2 pin: ");
    Serial.print(digitalRead(MQ2_PIN) == HIGH ? "HIGH" : "LOW");
    Serial.print(" | gasDetected: ");
    Serial.println(gasDetected ? "YES" : "NO");
  }

  if (millis() - lastStatusTime > 1000) {
    lastStatusTime = millis();
    Serial.print("TEMP:");
    Serial.print(isnan(lastTemp) ? -1 : lastTemp);
    Serial.print(",HUM:");
    Serial.print(isnan(lastHum) ? -1 : lastHum);
    Serial.print(",FLAME:");
    Serial.print(flameDetected ? 1 : 0);
    Serial.print(",SOIL:");
    Serial.print(soilRaw);
    Serial.print(",PUMP:");
    Serial.print(pumpOn ? 1 : 0);
    Serial.print(",GAS:");
    Serial.println(gasDetected ? 1 : 0);
  }
}
