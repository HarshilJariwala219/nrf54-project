#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>



LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup()
{
    pinMode(SENSOR_PIN, INPUT);

    Wire.setPins(P1_12, P1_11);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("PATH DETECTION");
}

void loop()
{
    int sensorValue = digitalRead(SENSOR_PIN);

    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);

    if (sensorValue == HIGH)
    {
        lcd.print("BLACK DETECTED");
    }
    else
    {
        lcd.print("WHITE DETECTED");
    }

    delay(200);
}