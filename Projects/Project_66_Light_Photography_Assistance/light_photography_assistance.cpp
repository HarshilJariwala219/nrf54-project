
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>


#define VERY_BRIGHT 100
#define BRIGHT 150
#define NORMAL 250
#define LOW_LIGHT 400

LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long lastDisplayTime = 0;
bool showSettings = false;

int lightValue = 0;

void setup()
{
    Serial.begin(115200);

    pinMode(LIGHT_SENSOR_PIN, INPUT);

    Wire.setPins(LCD_SDA, LCD_SCL);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("PROJECT 66");

    lcd.setCursor(0, 1);
    lcd.print("CAMERA ASSIST");

    Serial.println("PROJECT 66");
    Serial.println("CAMERA EXPOSURE ASSISTANT");

    delay(2000);
    lcd.clear();
}

void loop()
{
    lightValue = analogRead(LIGHT_SENSOR_PIN);

    String iso;
    String shutter;
    String aperture;
    String condition;

    if (lightValue < VERY_BRIGHT)
    {
        condition = "VERY BRIGHT";
        iso = "100";
        shutter = "1/500";
        aperture = "F8.0";
    }
    else if (lightValue < BRIGHT)
    {
        condition = "BRIGHT";
        iso = "200";
        shutter = "1/250";
        aperture = "F5.6";
    }
    else if (lightValue < NORMAL)
    {
        condition = "NORMAL";
        iso = "400";
        shutter = "1/125";
        aperture = "F4.0";
    }
    else if (lightValue < LOW_LIGHT)
    {
        condition = "LOW LIGHT";
        iso = "800";
        shutter = "1/60";
        aperture = "F2.8";
    }
    else
    {
        condition = "VERY LOW";
        iso = "1600";
        shutter = "1/30";
        aperture = "F2.0";
    }

    Serial.print("LIGHT: ");
    Serial.print(lightValue);
    Serial.print(" | CONDITION: ");
    Serial.println(condition);

    Serial.print("ISO: ");
    Serial.print(iso);
    Serial.print(" | SHUTTER: ");
    Serial.print(shutter);
    Serial.print(" | APERTURE: ");
    Serial.println(aperture);

    if (millis() - lastDisplayTime >= 2000)
    {
        lastDisplayTime = millis();
        showSettings = !showSettings;

        lcd.clear();

        if (!showSettings)
        {
            lcd.setCursor(0, 0);
            lcd.print("LIGHT: ");
            lcd.print(lightValue);

            lcd.setCursor(0, 1);
            lcd.print(condition);
        }
        else
        {
            lcd.setCursor(0, 0);
            lcd.print("ISO:");
            lcd.print(iso);
            lcd.print(" SH:");
            lcd.print(shutter);

            lcd.setCursor(0, 1);
            lcd.print("APERTURE:");
            lcd.print(aperture);
        }
    }

    delay(500);
}
