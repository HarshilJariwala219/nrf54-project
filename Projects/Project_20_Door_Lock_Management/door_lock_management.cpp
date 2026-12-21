
#include <Arduino.h>



// Servo positions
#define LOCK_POSITION   3606
#define UNLOCK_POSITION 7206

bool doorLocked = true;

int lastButtonState = HIGH;

void setup()
{
    Serial.begin(115200);

    // Configure push-button
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    // Configure servo PWM
    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    // Initially lock the door
    analogWrite(SERVO_PIN, LOCK_POSITION);

    Serial.println("Door Lock System Started");
    Serial.println("Door is LOCKED");
}

void loop()
{
    // Read push-button
    int buttonState = digitalRead(BUTTON_PIN);

    // Detect a new button press
    if (buttonState == LOW && lastButtonState == HIGH)
    {
        delay(30); // Debouncing

        // Confirm button is still pressed
        if (digitalRead(BUTTON_PIN) == LOW)
        {
            if (doorLocked == true)
            {
                // Unlock the door
                doorLocked = false;

                analogWrite(SERVO_PIN, UNLOCK_POSITION);

                Serial.println("DOOR UNLOCKED");
            }
            else
            {
                // Lock the door
                doorLocked = true;

                analogWrite(SERVO_PIN, LOCK_POSITION);

                Serial.println("DOOR LOCKED");
            }

            // Wait until button is released
            while (digitalRead(BUTTON_PIN) == LOW)
            {
                delay(10);
            }

            // Store released state
            lastButtonState = HIGH;
        }
    }
    else
    {
        lastButtonState = buttonState;
    }
}
