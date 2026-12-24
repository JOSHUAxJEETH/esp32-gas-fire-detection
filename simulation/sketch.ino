#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT22      // Simulator part. Use DHT11 on real hardware
#define FLAME_SENSOR 33    // Push button in simulation
#define MQ_SENSOR 34       // Potentiometer in simulation
#define GREEN_LED 27
#define YELLOW_LED 26
#define RED_LED 25
#define BUZZER 14
#define RELAY 32           // Active LOW

const int GAS_THRESHOLD = 1800;

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setState(bool green, bool yellow, bool red, bool fanOn, const char* msg) {
  digitalWrite(GREEN_LED, green);
  digitalWrite(YELLOW_LED, yellow);
  digitalWrite(RED_LED, red);
  digitalWrite(RELAY, fanOn ? LOW : HIGH);
  lcd.setCursor(0, 1);
  lcd.print(msg);
}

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
  pinMode(FLAME_SENSOR, INPUT_PULLUP);
  pinMode(MQ_SENSOR, INPUT);
  digitalWrite(RELAY, HIGH);

  lcd.setCursor(0, 0);
  lcd.print("Smart Home Gas");
  lcd.setCursor(0, 1);
  lcd.print("& Fire System");
  delay(2000);
  lcd.clear();
}

void loop() {
  bool fire = digitalRead(FLAME_SENSOR) == LOW;
  int gas = analogRead(MQ_SENSOR);
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  Serial.printf("Fire: %d | Gas: %d | Temp: %.1f C | Humidity: %.0f\n", fire, gas, t, h);

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(t, 1);
  lcd.print("C H:");
  lcd.print(h, 0);
  lcd.print("% ");

  if (fire) {                      // Fire has top priority
    setState(LOW, LOW, HIGH, false, "FIRE! FAN OFF   ");
    tone(BUZZER, 2000, 500);
  } else if (gas >= GAS_THRESHOLD) {
    setState(LOW, HIGH, LOW, true,  "GAS ALERT FAN ON");
    tone(BUZZER, 1200, 300);
  } else {
    setState(HIGH, LOW, LOW, false, "Status: NORMAL  ");
    noTone(BUZZER);
  }

  delay(1000);
}
