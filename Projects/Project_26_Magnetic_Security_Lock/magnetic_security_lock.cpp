
#include <Arduino.h>

#define LOCK_POSITION   3606
#define UNLOCK_POSITION 7206

int sensorValue = 0;
int baseline = 0;
int change = 0;

void setup()
{
    Serial.begin(115200);

    analogReadResolution(12);

    pinMode(HALL_SENSOR_PIN, INPUT);
    pinMode(LED_PIN, OUTPUT);

    digitalWrite(LED_PIN, LOW);

    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    // Start with door locked
    analogWrite(SERVO_PIN, LOCK_POSITION);

    delay(1000);

    // Calibrate without a magnet nearby
    long total = 0;

    for (int i = 0; i < 50; i++)
    {
        total += analogRead(HALL_SENSOR_PIN);
        delay(10);
    }

    baseline = total / 50;

    Serial.println("MAGNETIC SECURITY LOCK");
    Serial.println("----------------------");

    Serial.print("Baseline: ");
    Serial.println(baseline);

    Serial.println("SYSTEM LOCKED");
}

void loop()
{
    // Read Hall sensor
    sensorValue = analogRead(HALL_SENSOR_PIN);

    // Calculate magnetic field change
    change = sensorValue - baseline;

    // Display readings
    Serial.print("ADC: ");
    Serial.print(sensorValue);

    Serial.print(" | Baseline: ");
    Serial.print(baseline);

    Serial.print(" | Change: ");
    Serial.print(change);

    // Detect magnet
    if (change > 20 || change < -20)
    {
        // Unlock door
        analogWrite(SERVO_PIN, UNLOCK_POSITION);

        // Turn LED ON
        digitalWrite(LED_PIN, HIGH);

        Serial.println(" | MAGNET DETECTED - DOOR UNLOCKED");
    }
    else
    {
        // Lock door
        analogWrite(SERVO_PIN, LOCK_POSITION);

        // Turn LED OFF
        digitalWrite(LED_PIN, LOW);

        Serial.println(" | NO MAGNET - DOOR LOCKED");
    }

    delay(300);
}
