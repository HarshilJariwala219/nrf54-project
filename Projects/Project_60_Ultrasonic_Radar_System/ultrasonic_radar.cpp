
#include <Arduino.h>


// Servo PWM positions
#define MIN_SERVO_VALUE 3606
#define MAX_SERVO_VALUE 7206

void setup()
{
    Serial.begin(115200);

    // Ultrasonic sensor
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);

    // Servo configuration
    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    Serial.println("Ultrasonic Radar Started");
}

float getDistance()
{
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(3);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);

    digitalWrite(TRIG_PIN, LOW);

    unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);

    if (duration == 0)
    {
        return -1;
    }

    return duration * 0.0343 / 2;
}

void loop()
{
    // Scan from 0 to 180 degrees
    for (int angle = 0; angle <= 180; angle += 2)
    {
        int servoValue = map(
            angle,
            0, 180,
            MIN_SERVO_VALUE,
            MAX_SERVO_VALUE
        );

        analogWrite(SERVO_PIN, servoValue);

        delay(200);

        float distance = getDistance();

        Serial.print(angle);
        Serial.print(",");

        if (distance > 0)
        {
            Serial.println(distance);
        }
        else
        {
            Serial.println("No echo");
        }
    }

    // Scan from 180 back to 0 degrees
    for (int angle = 180; angle >= 0; angle -= 2)
    {
        int servoValue = map(
            angle,
            0, 180,
            MIN_SERVO_VALUE,
            MAX_SERVO_VALUE
        );

        analogWrite(SERVO_PIN, servoValue);

        delay(200);

        float distance = getDistance();

        Serial.print(angle);
        Serial.print(",");

        if (distance > 0)
        {
            Serial.println(distance);
        }
        else
        {
            Serial.println("No echo");
        }
    }
}
