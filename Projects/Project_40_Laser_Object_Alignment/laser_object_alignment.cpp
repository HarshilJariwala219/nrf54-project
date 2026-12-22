
#include <Arduino.h>


// Servo PWM positions
#define MIN_SERVO_VALUE 3606
#define MAX_SERVO_VALUE 7206

// LDR detection threshold
#define LDR_THRESHOLD 20

// Servo scanning settings
int servoValue = 5406;
int scanDirection = 1;

void setup()
{
    Serial.begin(115200);

    // Configure laser and LDR
    pinMode(LASER_PIN, OUTPUT);
    pinMode(LDR_PIN, INPUT);

    // Turn ON laser
    digitalWrite(LASER_PIN, HIGH);

    // Configure servo PWM
    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    // Start servo at middle position
    analogWrite(SERVO_PIN, servoValue);

    Serial.println("Laser Based Object Alignment Started");
}

void loop()
{
    // Read LDR sensor
    int ldrValue = analogRead(LDR_PIN);

    // Check whether laser light is detected
    if (ldrValue < LDR_THRESHOLD)
    {
        // Stop servo at detected position
        analogWrite(SERVO_PIN, servoValue);

        Serial.print("LASER DETECTED - ALIGNED");
        Serial.print(" | LDR: ");
        Serial.print(ldrValue);
        Serial.print(" | Servo PWM: ");
        Serial.println(servoValue);

        delay(100);
    }
    else
    {
        // Laser not detected: continue scanning
        servoValue += scanDirection * 10;

        // Reverse direction at maximum position
        if (servoValue >= MAX_SERVO_VALUE)
        {
            servoValue = MAX_SERVO_VALUE;
            scanDirection = -1;
        }

        // Reverse direction at minimum position
        if (servoValue <= MIN_SERVO_VALUE)
        {
            servoValue = MIN_SERVO_VALUE;
            scanDirection = 1;
        }

        // Move servo
        analogWrite(SERVO_PIN, servoValue);

        Serial.print("SEARCHING...");
        Serial.print(" | LDR: ");
        Serial.print(ldrValue);
        Serial.print(" | Servo PWM: ");
        Serial.println(servoValue);

        delay(25);
    }
}
