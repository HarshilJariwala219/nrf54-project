
#include <Arduino.h>
#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>

// Create RTC and LCD objects
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup()
{
    Serial.begin(115200);

    // Start I2C communication
    Wire.setPins(P1_12, P1_11);
    Wire.begin();

    // Initialize LCD
    lcd.init();
    lcd.backlight();

    // Initialize RTC
    if (!rtc.begin())
    {
        Serial.println("RTC not found!");
        lcd.print("RTC NOT FOUND");
        while (1);
    }

    // Set RTC time using compilation date and time
    if (rtc.lostPower())
    {
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }

    Serial.println("DS3231 RTC Started");
}

void loop()
{
    // Read current date and time
    DateTime now = rtc.now();

    // Display time on LCD
    lcd.setCursor(0, 0);
    lcd.print("Time: ");

    if (now.hour() < 10) lcd.print("0");
    lcd.print(now.hour());
    lcd.print(":");

    if (now.minute() < 10) lcd.print("0");
    lcd.print(now.minute());
    lcd.print(":");

    if (now.second() < 10) lcd.print("0");
    lcd.print(now.second());

    // Display date on LCD
    lcd.setCursor(0, 1);

    if (now.day() < 10) lcd.print("0");
    lcd.print(now.day());
    lcd.print("/");

    if (now.month() < 10) lcd.print("0");
    lcd.print(now.month());
    lcd.print("/");

    lcd.print(now.year());

    // Print time to Serial Monitor
    Serial.print("Date: ");
    Serial.print(now.day());
    Serial.print("/");
    Serial.print(now.month());
    Serial.print("/");
    Serial.print(now.year());

    Serial.print("  Time: ");
    Serial.print(now.hour());
    Serial.print(":");
    Serial.print(now.minute());
    Serial.print(":");
    Serial.println(now.second());

    delay(1000);
}
