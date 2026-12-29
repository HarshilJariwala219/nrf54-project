#include <Arduino.h>


void setup()
{
    Serial.begin(115200);

    pinMode(SENSOR_PIN, INPUT);

    Serial.println("OBSTACLE DETECTION SYSTEM");
    Serial.println("-------------------------");
}

void loop()
{
    int sensorValue = digitalRead(SENSOR_PIN);

    if (sensorValue == LOW)
    {
        Serial.println("OBSTACLE DETECTED");
    }
    else
    {
        Serial.println("NO OBSTACLE");
    }

    delay(300);
}