
#include <Arduino.h>


int sensorValue = 0;
int baseline = 0;
int change = 0;

void setup()
{
    Serial.begin(115200);

    analogReadResolution(12);

    delay(1000);

    // Calibrate the sensor without a magnet nearby
    long total = 0;

    for (int i = 0; i < 50; i++)
    {
        total += analogRead(HALL_SENSOR_PIN);
        delay(10);
    }

    baseline = total / 50;

    Serial.println("MAGNETIC FIELD DETECTOR");
    Serial.println("-----------------------");
    Serial.print("Baseline: ");
    Serial.println(baseline);
}

void loop()
{
    sensorValue = analogRead(HALL_SENSOR_PIN);

    change = sensorValue - baseline;

    Serial.print("ADC: ");
    Serial.print(sensorValue);

    Serial.print(" | Change: ");
    Serial.print(change);

    if (change > 20 || change < -20)
    {
        Serial.println(" | MAGNET DETECTED");
    }
    else
    {
        Serial.println(" | NO MAGNET");
    }

    delay(300);
}
