// Academic prototype; adapted from Appendix A of the project report.
// NOT a certified safety device. Gas index is uncalibrated, not ppm.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <BluetoothSerial.h>

#define DHTPIN 13
#define DHTTYPE DHT11
#define GAS_PIN 36
#define BUZZER_PIN 25
#define I2C_ADDR 0x27

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(I2C_ADDR, 16, 2);
BluetoothSerial SerialBT;

const float TEMP_LIMIT = 40.0;
const float HUM_LIMIT = 95.0;
const int GAS_LIMIT = 400; // Uncalibrated index, not a safety limit.

void buzzerSOS() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(150);
    digitalWrite(BUZZER_PIN, LOW);
    delay(150);
  }
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(400);
    digitalWrite(BUZZER_PIN, LOW);
    delay(200);
  }
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(150);
    digitalWrite(BUZZER_PIN, LOW);
    delay(150);
  }
  delay(1000);
}

void setup() {
  Serial.begin(115200);
  SerialBT.begin("SmartMineGuard");
  dht.begin();
  lcd.init();
  lcd.backlight();
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  lcd.setCursor(0, 0);
  lcd.print(" Smart MineGuard");
  lcd.setCursor(0, 1);
  lcd.print(" Initializing ");
  delay(2000);
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int gasRaw = analogRead(GAS_PIN);
  int gasVal = map(gasRaw, 0, 4095, 0, 1000);

  bool tempAlert = temp >= TEMP_LIMIT;
  bool humAlert = hum >= HUM_LIMIT;
  bool gasAlert = gasVal >= GAS_LIMIT;
  bool sensorError = isnan(temp) || isnan(hum);
  bool alert = tempAlert || humAlert || gasAlert || sensorError;

  lcd.clear();
  lcd.setCursor(0, 0);
  if (sensorError) {
    lcd.print("DHT read error");
  } else {
    lcd.print("T:"); lcd.print(temp, 1); lcd.print((char)223); lcd.print("C ");
    lcd.print("H:"); lcd.print(hum, 0); lcd.print("%");
  }
  lcd.setCursor(0, 1);
  lcd.print("Gas idx:"); lcd.print(gasVal);
  if (alert) {
    lcd.setCursor(15, 1);
    lcd.print("A");
  }

  if (SerialBT.hasClient()) {
    SerialBT.printf("Temp: %.1f C | Humidity: %.1f %% | Gas index: %d\n", temp, hum, gasVal);
    if (alert) {
      SerialBT.println("ALERT: Prototype threshold or sensor fault");
      if (tempAlert) SerialBT.printf("High Temperature: %.1f C\n", temp);
      if (humAlert) SerialBT.printf("High Humidity: %.1f %%\n", hum);
      if (gasAlert) SerialBT.printf("Elevated gas index: %d (uncalibrated)\n", gasVal);
      if (sensorError) SerialBT.println("DHT sensor read error");
      SerialBT.println("----------------------------");
    }
  }
  if (alert) {
    buzzerSOS();
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
  delay(2000);
}
