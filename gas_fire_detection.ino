#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ========== Pin Configuration ==========
#define DHTPIN 4
#define DHTTYPE DHT11
#define FLAME_SENSOR 33
#define MQ_SENSOR 34
#define GREEN_LED 27
#define YELLOW_LED 26
#define RED_LED 25
#define BUZZER 14
#define RELAY 32  // Controls fan relay (Active LOW)

// ========== Objects ==========
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Try 0x3F if 0x27 doesn’t work

void setup() {
  Serial.begin(115200);
  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RELAY, OUTPUT);

  pinMode(FLAME_SENSOR, INPUT);
  pinMode(MQ_SENSOR, INPUT);

  digitalWrite(RELAY, HIGH); // Fan OFF initially (relay active LOW)

  lcd.setCursor(0, 0);
  lcd.print("Smart Home Gas");
  lcd.setCursor(0, 1);
  lcd.print("& Fire System");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Read sensors
  int flameDetected = digitalRead(FLAME_SENSOR);
  int gasValue = analogRead(MQ_SENSOR);
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  Serial.print("Flame: ");
  Serial.print(flameDetected);
  Serial.print(" | Gas: ");
  Serial.print(gasValue);
  Serial.print(" | Temp: ");
  Serial.print(temperature);
  Serial.print("°C | Humidity: ");
  Serial.println(humidity);

  // LCD Display (Top line)
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print("C H:");
  lcd.print(humidity, 0);
  lcd.print("% ");

  int gasThreshold = 1800; // Adjust based on your MQ sensor readings

  // ---------- Normal Condition ----------
  if (flameDetected == HIGH && gasValue < gasThreshold) {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);
    digitalWrite(RELAY, HIGH);  // Fan OFF (relay is active LOW)

    lcd.setCursor(0, 1);
    lcd.print("Status: NORMAL   ");
  }

  // ---------- Gas Warning ----------
  else if (gasValue >= gasThreshold) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    tone(BUZZER, 1200, 300);
    digitalWrite(RELAY, LOW);  // Fan ON (active LOW)

    lcd.setCursor(0, 1);
    lcd.print("GAS ALERT! FAN ON");
  }

  // ---------- Fire Detected ----------
  else if (flameDetected == LOW) { // LOW means flame detected for most modules
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER, 2000, 500);
    digitalWrite(RELAY, LOW);  // Fan ON (active LOW)

    lcd.setCursor(0, 1);
    lcd.print("FIRE ALERT! FANON");
  }

  delay(1000);
}

