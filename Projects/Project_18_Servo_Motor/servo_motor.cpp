
#include <Arduino.h>


void setup()
{
    // Use 16-bit PWM resolution
    analogWriteResolution(16);

    // SG90 servo requires a 50 Hz PWM signal
    analogWritePinFrequency(SERVO_PIN, 50);
}

void loop()
{
    // First position
    analogWrite(SERVO_PIN, 3606);
    delay(2000);

    // Middle position
    analogWrite(SERVO_PIN, 5406);
    delay(2000);

    // Last position
    analogWrite(SERVO_PIN, 7206);
    delay(2000);

}
