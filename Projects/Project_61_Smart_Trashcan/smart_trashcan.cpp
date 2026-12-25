
#include <Arduino.h>



// Servo positions
#define MIN_SERVO_VALUE 3606
#define MAX_SERVO_VALUE 7206

void setup()
{
    Serial.begin(115200);

    // Configure touch sensor
    pinMode(TOUCH_PIN, INPUT);

    // Configure servo PWM
    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    // Initially close the lid
    analogWrite(SERVO_PIN, MIN_SERVO_VALUE);

    delay(500);

    Serial.println("Smart Trashcan Ready!");
}

void loop()
{
    // Read touch sensor
    int sensorState = digitalRead(TOUCH_PIN);

    // Check whether sensor is activated
    if (sensorState == HIGH)
    {
        Serial.println("Touch Detected!");

        // Open lid to 90 degrees
        analogWrite(SERVO_PIN, 7206);

        Serial.println("Trashcan Lid OPEN");

        // Keep lid open for 3 seconds
        delay(3000);

        // Close lid
        analogWrite(SERVO_PIN, MIN_SERVO_VALUE);

        Serial.println("Trashcan Lid CLOSED");

        // Wait until touch is released
        while (digitalRead(TOUCH_PIN) == HIGH)
        {
            delay(50);
        }
    }

    delay(50);
}
