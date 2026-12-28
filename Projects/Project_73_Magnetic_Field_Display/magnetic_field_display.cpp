
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>


LiquidCrystal_I2C lcd(0x27, 16, 2);

int baseline = 0;

void setup()
{
    Serial.begin(115200);

    analogReadResolution(12);

    Wire.setPins(P1_12, P1_11);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("MAGNETIC FIELD");

    lcd.setCursor(0, 1);
    lcd.print("Calibrating...");

    Serial.println("MAGNETIC FIELD DISPLAY");
    Serial.println("Keep magnet away during calibration");

    long total = 0;

    for (int i = 0; i < 20; i++)
    {
        total += analogRead(HALL_PIN);
        delay(50);
    }

    baseline = total / 20;

    lcd.clear();

    Serial.print("Baseline ADC: ");
    Serial.println(baseline);
}

void loop()
{
    int reading = analogRead(HALL_PIN);

    int change = reading - baseline;

    Serial.print("ADC: ");
    Serial.print(reading);

    Serial.print(" | Change: ");

    if (change >= 0)
    {
        Serial.print("+");
    }

    Serial.println(change);

    lcd.setCursor(0, 0);
    lcd.print("ADC: ");
    lcd.print(reading);
    lcd.print("    ");

    lcd.setCursor(0, 1);
    lcd.print("Change: ");

    if (change >= 0)
    {
        lcd.print("+");
    }

    lcd.print(change);
    lcd.print("    ");

    delay(500);
}
