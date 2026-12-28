#include <Arduino.h>


int baseline = 0;
int threshold = 20;

void setup()
{
    Serial.begin(115200);

    analogReadResolution(12);

    Serial.println("MAGNET POLE DETECTOR");
    Serial.println("--------------------");

    Serial.println("Keep magnet away...");
    delay(2000);

    long total = 0;

    for (int i = 0; i < 20; i++)
    {
        total += analogRead(HALL_PIN);
        delay(50);
    }

    baseline = total / 20;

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
    Serial.print(change);

    if (change > threshold)
    {
        Serial.println(" | POSITIVE FIELD CHANGE");
    }
    else if (change < -threshold)
    {
        Serial.println(" | NEGATIVE FIELD CHANGE");
    }
    else
    {
        Serial.println(" | NO SIGNIFICANT FIELD CHANGE");
    }

    delay(500);
}