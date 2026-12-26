
#include <Arduino.h>
#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;

void setColor(int red, int green, int blue)
{
    analogWrite(RED_PIN, red);
    analogWrite(GREEN_PIN, green);
    analogWrite(BLUE_PIN, blue);
}

void setup()
{
    Serial.begin(115200);

    pinMode(RED_PIN, OUTPUT);
    pinMode(GREEN_PIN, OUTPUT);
    pinMode(BLUE_PIN, OUTPUT);

    analogWriteResolution(8);

    Wire.setPins(RTC_SDA, RTC_SCL);
    Wire.begin();

    if (!rtc.begin())
    {
        Serial.println("RTC NOT FOUND!");
        while (1);
    }

    Serial.println("AMBIANCE LIGHTING STARTED!");
}

void loop()
{
    DateTime now = rtc.now();

    int hour = now.hour();

    Serial.print("Date: ");
    Serial.print(now.day());
    Serial.print("/");
    Serial.print(now.month());
    Serial.print("/");
    Serial.println(now.year());

    Serial.print("Time: ");
    Serial.print(now.hour());
    Serial.print(":");
    Serial.print(now.minute());
    Serial.print(":");
    Serial.println(now.second());

    if (hour >= 6 && hour < 12)
    {
        setColor(255, 255, 0);
        Serial.println("MORNING - YELLOW");
    }
    else if (hour >= 12 && hour < 17)
    {
        setColor(0, 0, 255);
        Serial.println("AFTERNOON - BLUE");
    }
    else if (hour >= 17 && hour < 20)
    {
        setColor(255, 80, 0);
        Serial.println("EVENING - ORANGE");
    }
    else
    {
        setColor(180, 0, 255);
        Serial.println("NIGHT - PURPLE");
    }

    Serial.println("----------------------");

    delay(1000);
}
