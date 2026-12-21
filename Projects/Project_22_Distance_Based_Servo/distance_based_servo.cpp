
#include <Arduino.h>


// Servo PWM positions
#define MIN_SERVO_VALUE 3606
#define MAX_SERVO_VALUE 7206

// Distance range
#define MIN_DISTANCE 5
#define MAX_DISTANCE 30

void setup()
{
    Serial.begin(115200);

    // Configure ultrasonic sensor
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);

    // Configure servo PWM
    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    // Initial servo position
    analogWrite(SERVO_PIN, MIN_SERVO_VALUE);

    Serial.println("Distance Based Servo Started");
}

void loop()
{
    // Send ultrasonic trigger pulse
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(3);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);

    digitalWrite(TRIG_PIN, LOW);

    // Measure echo duration
    unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);

    if (duration > 0)
    {
        // Calculate distance in cm
        float distance = duration * 0.0343 / 2;

        // Keep distance within our selected range
        distance = constrain(distance, MIN_DISTANCE, MAX_DISTANCE);

        // Convert distance into servo PWM value
        int servoValue = map(
            (int)(distance * 100),
            MIN_DISTANCE * 100,
            MAX_DISTANCE * 100,
            MIN_SERVO_VALUE,
            MAX_SERVO_VALUE
        );

        // Move servo according to distance
        analogWrite(SERVO_PIN, servoValue);

        Serial.print("Distance: ");
        Serial.print(distance);
        Serial.print(" cm | Servo PWM: ");
        Serial.println(servoValue);
    }
    else
    {
        Serial.println("No valid echo received");
    }

    delay(100);
}
