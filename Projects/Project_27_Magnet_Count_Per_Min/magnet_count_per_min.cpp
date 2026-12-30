
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>


LiquidCrystal_I2C lcd(0x27, 16, 2);

int sensorValue = 0;
int baseline = 0;
int change = 0;

int magnetCount = 0;

bool magnetDetected = false;

unsigned long startTime = 0;
unsigned long elapsedTime = 0;

void setup()
{
    Serial.begin(115200);

    analogReadResolution(12);

    Wire.setPins(P1_12, P1_11);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("MAGNET COUNTER");

    // Calibrate without magnet
    long total = 0;

    for (int i = 0; i < 50; i++)
    {
        total += analogRead(HALL_SENSOR_PIN);
        delay(10);
    }

    baseline = total / 50;

    startTime = millis();

    lcd.setCursor(0, 1);
    lcd.print("Count: 0");

    Serial.println("MAGNET COUNT PER MINUTE");
    Serial.print("Baseline: ");
    Serial.println(baseline);
}

void loop()
{
    sensorValue = analogRead(HALL_SENSOR_PIN);

    change = sensorValue - baseline;

    // Detect magnet
    if ((change > 30 || change < -30) && !magnetDetected)
    {
        magnetCount++;

        magnetDetected = true;

        Serial.print("Magnet Pass: ");
        Serial.println(magnetCount);
    }

    // Magnet has moved away
    if (change <= 30 && change >= -30)
    {
        magnetDetected = false;
    }

    // Display count on LCD
    lcd.setCursor(0, 0);
    lcd.print("MAGNET COUNTER  ");

    lcd.setCursor(0, 1);
    lcd.print("Count: ");
    lcd.print(magnetCount);
    lcd.print("       ");

    // Check whether one minute has passed
    elapsedTime = millis() - startTime;

    if (elapsedTime >= 60000)
    {
        Serial.print("PASSES PER MINUTE: ");
        Serial.println(magnetCount);

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("PASSES PER MIN");

        lcd.setCursor(0, 1);
        lcd.print("Total: ");
        lcd.print(magnetCount);

        delay(3000);

        magnetCount = 0;
        startTime = millis();

        lcd.clear();
    }

    delay(20);
}
