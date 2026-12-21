
#include <Arduino.h>


// Servo PWM positions
#define MIN_SERVO_VALUE 3606
#define MAX_SERVO_VALUE 7206

// Joystick reading range
#define MIN_JOYSTICK 0
#define MAX_JOYSTICK 939

void setup()
{
    Serial.begin(115200);

    // Configure joystick
    pinMode(JOYSTICK_X, INPUT);

    // Configure servo PWM
    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    // Set servo to initial position
    analogWrite(SERVO_PIN, 5406);

    Serial.println("Joystick Controlled Servo Started");
}

void loop()
{
    // Read joystick X-axis
    int xValue = analogRead(JOYSTICK_X);

    // Keep joystick reading within calibrated range
    xValue = constrain(xValue, MIN_JOYSTICK, MAX_JOYSTICK);

    // Convert joystick reading into servo PWM value
    int servoValue = map(
        xValue,
        MIN_JOYSTICK,
        MAX_JOYSTICK,
        MIN_SERVO_VALUE,
        MAX_SERVO_VALUE
    );

    // Move servo according to joystick position
    analogWrite(SERVO_PIN, servoValue);

    // Display readings
    Serial.print("Joystick X: ");
    Serial.print(xValue);

    Serial.print(" | Servo PWM: ");
    Serial.println(servoValue);

    delay(20);
}
