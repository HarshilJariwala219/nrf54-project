
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int sensorValue = 0;
int baseline = 0;
int change = 0;

void setup()
{
    Serial.begin(115200);

    analogReadResolution(12);

    pinMode(HALL_SENSOR_PIN, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(BUZZER_PIN, LOW);

    Wire.setPins(P1_12, P1_11);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("DOOR SECURITY");

    lcd.setCursor(0, 1);
    lcd.print("Calibrating...");

    delay(1000);

    // Calibrate with magnet nearby (door closed)
    long total = 0;

    for (int i = 0; i < 50; i++)
    {
        total += analogRead(HALL_SENSOR_PIN);
        delay(10);
    }

    baseline = total / 50;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("DOOR CLOSED");

    lcd.setCursor(0, 1);
    lcd.print("Alarm: OFF");

    Serial.println("MAGNETIC DOOR ALARM");
    Serial.print("Closed Door Baseline: ");
    Serial.println(baseline);
}

void loop()
{
    sensorValue = analogRead(HALL_SENSOR_PIN);

    change = sensorValue - baseline;

    Serial.print("ADC: ");
    Serial.print(sensorValue);

    Serial.print(" | Change: ");
    Serial.println(change);

    // Magnet moved away from sensor
    if (change > 30 || change < -30)
    {
        lcd.setCursor(0, 0);
        lcd.print("DOOR OPEN!      ");

        lcd.setCursor(0, 1);
        lcd.print("ALARM: ON       ");

        digitalWrite(BUZZER_PIN, HIGH);

        Serial.println("DOOR OPEN - ALARM ON");
    }
    else
    {
        lcd.setCursor(0, 0);
        lcd.print("DOOR CLOSED     ");

        lcd.setCursor(0, 1);
        lcd.print("ALARM: OFF      ");

        digitalWrite(BUZZER_PIN, LOW);

        Serial.println("DOOR CLOSED - ALARM OFF");
    }

    delay(300);
}
