
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// DHT11 Sensor
#define DHTPIN 2
#define DHTTYPE DHT11

// Fan control pin
#define FAN_PIN 9

// 16x4 I2C LCD
LiquidCrystal_I2C lcd(0x27, 16, 4);

DHT dht(DHTPIN, DHTTYPE);

// Temperature limit
const float TEMP_LIMIT = 30.0;

void setup() {

  Serial.begin(9600);

  dht.begin();

  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print(" AUTOMATIC FAN");

  lcd.setCursor(0, 1);
  lcd.print("Temperature Ctrl");

  lcd.setCursor(0, 2);
  lcd.print("Initializing...");

  delay(2000);
  lcd.clear();
}

void loop() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Check sensor reading
  if (isnan(temperature) || isnan(humidity)) {

    digitalWrite(FAN_PIN, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SENSOR ERROR");

    Serial.println("Sensor Error");

    delay(2000);
    return;
  }

  // Fan control
  bool fanStatus = (temperature >= TEMP_LIMIT);

  if (fanStatus) {
    digitalWrite(FAN_PIN, HIGH);
  }
  else {
    digitalWrite(FAN_PIN, LOW);
  }

  // LCD line 1: Project name
  lcd.setCursor(0, 0);
  lcd.print("AUTO COOLING FAN");

  // LCD line 2: Temperature
  lcd.setCursor(0, 1);
  lcd.print("Temp: ");
  lcd.print(temperature, 1);
  lcd.print((char)223);
  lcd.print("C    ");

  // LCD line 3: Humidity
  lcd.setCursor(0, 2);
  lcd.print("Humidity: ");
  lcd.print(humidity, 0);
  lcd.print("%    ");

  // LCD line 4: Fan status
  lcd.setCursor(0, 3);
  lcd.print("Fan: ");
  lcd.print(fanStatus ? "ON " : "OFF");
  lcd.print(" Limit:30C");

  // Serial Monitor output
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.print("% | Fan: ");
  Serial.println(fanStatus ? "ON" : "OFF");

  delay(2000);
}
