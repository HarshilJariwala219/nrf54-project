
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>



LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup()
{
    Serial.begin(115200);

    // Laser setup
    pinMode(LASER_PIN, OUTPUT);
    digitalWrite(LASER_PIN, HIGH);

    // LDR setup
    pinMode(LDR_PIN, INPUT);

    // LCD setup
    Wire.setPins(P1_12, P1_11);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("LASER SECURITY");

    lcd.setCursor(0, 1);
    lcd.print("System Starting");

    delay(2000);
    lcd.clear();
}

void loop()
{
    int ldrValue = analogRead(LDR_PIN);

    Serial.print("LDR Value: ");
    Serial.println(ldrValue);

    lcd.setCursor(0, 0);
    lcd.print("                ");

    lcd.setCursor(0, 1);
    lcd.print("                ");

    if (ldrValue > 400)
    {
        lcd.setCursor(0, 0);
        lcd.print("INTRUDER ALERT!");

        lcd.setCursor(0, 1);
        lcd.print("Beam Interrupted");
    }
    else
    {
        lcd.setCursor(0, 0);
        lcd.print("SYSTEM SECURE");

        lcd.setCursor(0, 1);
        lcd.print("Monitoring...");
    }

    delay(200);
}
