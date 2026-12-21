
#include <Arduino.h>


#define HOME_POSITION     3606
#define DETECTED_POSITION 7206

void setup()
{
    Serial.begin(115200);

    // Configure IR sensor
    pinMode(IR_SENSOR_PIN, INPUT);

    // Configure servo PWM
    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    // Initial servo position
    analogWrite(SERVO_PIN, HOME_POSITION);

    Serial.println("Motion Actuated Servo Started");
}

void loop()
{
    int sensorValue = digitalRead(IR_SENSOR_PIN);

    if (sensorValue == LOW)
    {
        // Object detected
        analogWrite(SERVO_PIN, DETECTED_POSITION);

        Serial.println("OBJECT DETECTED - SERVO ACTIVATED");
    }
    else
    {
        // No object detected
        analogWrite(SERVO_PIN, HOME_POSITION);

        Serial.println("NO OBJECT - SERVO AT HOME");
    }

    delay(100);
}
