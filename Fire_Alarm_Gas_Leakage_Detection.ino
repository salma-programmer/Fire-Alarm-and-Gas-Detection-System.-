#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11
#define FLAME_PIN 3
#define GAS_PIN A0
#define BUZZER_PIN 8
#define LED_PIN 9

const bool GAS_CONNECTED = true;
const bool FLAME_HIGH_IS_FIRE = true;
const int GAS_LIMIT = 250;
const unsigned long WARMUP_MS = 0;   // بدون تسخين

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  pinMode(FLAME_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Starting...");
  delay(3000);
  lcd.clear();
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  int gas = 0;
  if (GAS_CONNECTED) {
    gas = analogRead(GAS_PIN);
  }

  bool warm = (millis() > WARMUP_MS);
  bool flame = (digitalRead(FLAME_PIN) == (FLAME_HIGH_IS_FIRE ? HIGH : LOW));
  bool gasAlarm = GAS_CONNECTED && warm && (gas >= GAS_LIMIT);

  // السطر الأول: الحرارة والرطوبة
  lcd.setCursor(0, 0);
  if (isnan(temp) || isnan(hum)) {
    lcd.print("T:-- H:--       ");
  } else {
    lcd.print("T:");
    lcd.print(temp, 0);
    lcd.print("C H:");
    lcd.print(hum, 0);
    lcd.print("%   ");
  }

  // السطر الثاني: الحالة
  lcd.setCursor(0, 1);
  if (flame) {
    lcd.print("!! FIRE !!      ");
  } else if (gasAlarm) {
    lcd.print("!! GAS !! ");
    lcd.print(gas);
    lcd.print("   ");
  } else if (GAS_CONNECTED && !warm) {
    lcd.print("Warm up Gas:");
    lcd.print(gas);
    lcd.print("   ");
  } else if (GAS_CONNECTED) {
    lcd.print("Safe  Gas:");
    lcd.print(gas);
    lcd.print("   ");
  } else {
    lcd.print("Safe            ");
  }

  // الإنذار
  if (flame || gasAlarm) {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }

  delay(500);
}
