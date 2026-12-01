#include <Arduino.h>
#include <DHT.h>

// =====================================
// SENSOR AND FAN
// =====================================

#define DHTPIN 2
#define DHTTYPE DHT11
#define FAN_PIN 9

DHT dht(DHTPIN, DHTTYPE);

const float FAN_ON_TEMP = 23.0;
const float FAN_OFF_TEMP = 23.0;

bool fanStatus = false;

// =====================================
// I2C CONNECTIONS
// =====================================

#define SDA_PIN 4
#define SCL_PIN 5

#define LCD_ADDRESS 0x27

// =====================================
// LCD CONTROL BITS
// =====================================

#define LCD_RS 0x01
#define LCD_EN 0x04
#define LCD_BL 0x08

byte backlightState = LCD_BL;

// =====================================
// SOFTWARE I2C FUNCTIONS
// =====================================

void releasePin(byte pin)
{
  pinMode(pin, INPUT_PULLUP);
}

void pullLow(byte pin)
{
  digitalWrite(pin, LOW);
  pinMode(pin, OUTPUT);
}

void i2cStart()
{
  releasePin(SDA_PIN);
  releasePin(SCL_PIN);
  delayMicroseconds(10);

  pullLow(SDA_PIN);
  delayMicroseconds(10);

  pullLow(SCL_PIN);
  delayMicroseconds(10);
}

void i2cStop()
{
  pullLow(SDA_PIN);
  delayMicroseconds(10);

  releasePin(SCL_PIN);
  delayMicroseconds(10);

  releasePin(SDA_PIN);
  delayMicroseconds(10);
}

bool i2cWrite(byte data)
{
  for (byte i = 0; i < 8; i++)
  {
    if (data & 0x80)
      releasePin(SDA_PIN);
    else
      pullLow(SDA_PIN);

    delayMicroseconds(10);

    releasePin(SCL_PIN);
    delayMicroseconds(10);

    pullLow(SCL_PIN);
    data <<= 1;
  }

  releasePin(SDA_PIN);
  delayMicroseconds(10);

  releasePin(SCL_PIN);
  delayMicroseconds(10);

  bool ack = (digitalRead(SDA_PIN) == LOW);

  pullLow(SCL_PIN);
  delayMicroseconds(10);

  return ack;
}

// =====================================
// LCD I2C FUNCTIONS
// =====================================

void lcdExpanderWrite(byte data)
{
  i2cStart();

  i2cWrite(LCD_ADDRESS << 1);
  i2cWrite(data | backlightState);

  i2cStop();
}

void lcdPulseEnable(byte data)
{
  lcdExpanderWrite(data | LCD_EN);
  delayMicroseconds(10);

  lcdExpanderWrite(data & ~LCD_EN);
  delayMicroseconds(100);
}

void lcdWrite4Bits(byte data)
{
  lcdExpanderWrite(data);
  lcdPulseEnable(data);
}

void lcdSend(byte value, byte mode)
{
  byte highNibble = value & 0xF0;
  byte lowNibble = (value << 4) & 0xF0;

  lcdWrite4Bits(highNibble | mode);
  lcdWrite4Bits(lowNibble | mode);
}

void lcdCommand(byte command)
{
  lcdSend(command, 0);

  if (command == 0x01 || command == 0x02)
    delay(3);
}

void lcdPrintChar(char character)
{
  lcdSend(character, LCD_RS);
}

void lcdPrint(const char *message)
{
  while (*message)
  {
    lcdPrintChar(*message);
    message++;
  }
}

void lcdClear()
{
  lcdCommand(0x01);
  delay(3);
}

void lcdSetCursor(byte column, byte row)
{
  byte rowAddress[] = {0x00, 0x40};

  lcdCommand(0x80 | (column + rowAddress[row]));
}

// =====================================
// BACKLIGHT CONTROL
// =====================================

void lcdBacklightOn()
{
  backlightState = LCD_BL;
  lcdExpanderWrite(0);
}

void lcdBacklightOff()
{
  backlightState = 0;
  lcdExpanderWrite(0);
}

// =====================================
// LCD INITIALIZATION
// =====================================

void lcdInit()
{
  delay(100);

  lcdWrite4Bits(0x30);
  delay(10);

  lcdWrite4Bits(0x30);
  delay(10);

  lcdWrite4Bits(0x30);
  delay(10);

  lcdWrite4Bits(0x20);
  delay(10);

  lcdCommand(0x28);  // 4-bit, 2-line mode
  lcdCommand(0x08);  // Display OFF
  lcdClear();
  lcdCommand(0x06);  // Cursor moves right
  lcdCommand(0x0C);  // Display ON, cursor OFF
}

// =====================================
// PRINT ONE FULL LCD LINE (16 chars)
// =====================================

void printLine(byte row, const char *text)
{
  char buffer[17];

  // Pads with spaces to remove old characters
  snprintf(buffer, sizeof(buffer), "%-16s", text);

  lcdSetCursor(0, row);
  lcdPrint(buffer);
}

// =====================================
// SETUP
// =====================================

void setup()
{
  Serial.begin(9600);

  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);

  dht.begin();

  releasePin(SDA_PIN);
  releasePin(SCL_PIN);
  lcdInit();
  lcdBacklightOn();

  printLine(0, "AUTO FAN");
  printLine(1, "Starting...");

  delay(2000);
  lcdClear();
}

// =====================================
// MAIN LOOP
// =====================================

void loop()
{
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // SENSOR ERROR CHECK
  if (isnan(temperature) || isnan(humidity))
  {
    fanStatus = false;
    digitalWrite(FAN_PIN, LOW);

    printLine(0, "DHT11 ERROR");
    printLine(1, "Fan:OFF");

    Serial.println("Sensor Error!");

    delay(2000);
    return;
  }

  // FAN ON / OFF
  bool oldStatus = fanStatus;

  if (temperature >= FAN_ON_TEMP)
  {
    fanStatus = true;
  }
  else if (temperature <= FAN_OFF_TEMP)
  {
    fanStatus = false;
  }

  digitalWrite(FAN_PIN, fanStatus ? HIGH : LOW);

  // Restart the LCD after the fan switches,
  // in case electrical noise disturbed it
  if (fanStatus != oldStatus)
  {
    delay(200);
    lcdInit();
  }

  // LCD DISPLAY
  char line[17];

  // Row 1:  Temp:30.3 H:60.0
  // Arduino snprintf cannot print decimals, so use dtostrf
  char tempText[8];
  char humText[8];
  dtostrf(temperature, 4, 1, tempText);
  dtostrf(humidity, 4, 1, humText);

  snprintf(line, sizeof(line), "Temp:%s H:%s",
           tempText, humText);
  printLine(0, line);

  // Row 2:  Fan:ON
  printLine(1, fanStatus ? "Fan:ON" : "Fan:OFF");

  // SERIAL MONITOR
  Serial.print("Time: ");
  Serial.print(millis() / 1000);   // seconds since start
  Serial.print(" s | Temperature: ");
  Serial.print(temperature, 1);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity, 1);
  Serial.print("% | Fan: ");
  Serial.print(fanStatus ? "ON" : "OFF");
  Serial.println();

  delay(2000);
}
