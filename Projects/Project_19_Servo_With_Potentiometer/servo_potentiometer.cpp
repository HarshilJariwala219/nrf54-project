
#include <Arduino.h>



void setup()
{
    Serial.begin(115200);

    // Set PWM resolution to 16 bits
    analogWriteResolution(16);

    // SG90 requires a 50 Hz PWM signal
    analogWritePinFrequency(SERVO_PIN, 50);
}

void loop()
{
    // Read potentiometer
    int potValue = analogRead(POT_PIN);

    // Convert potentiometer reading into servo PWM value
    int servoValue = map(potValue, 0, 937, 3606, 7206);

    // Control servo
    analogWrite(SERVO_PIN, servoValue);

    // Display readings
    Serial.print("Potentiometer: ");
    Serial.print(potValue);

    Serial.print(" | Servo PWM: ");
    Serial.println(servoValue);

    delay(20);
}
