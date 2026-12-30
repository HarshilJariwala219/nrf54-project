
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD address and size
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup()
{
    // Configure I2C pins
    Wire.setPins(P1_12, P1_11);
    Wire.begin();

    // Initialize LCD
    lcd.init();
    lcd.backlight();

    // Display first line
    lcd.setCursor(0, 0);
    lcd.print("HELLO!");

    // Display second line
    lcd.setCursor(0, 1);
    lcd.print("I2C LCD WORKING");
}

void loop()
{
}
