
#include <Arduino.h>

// Timing settings
#define DOUBLE_PRESS_TIME 400
#define LONG_PRESS_TIME   1000

// Button variables
int pressCount = 0;

bool buttonState = HIGH;
bool lastButtonState = HIGH;
bool longPressDetected = false;

unsigned long pressStartTime = 0;
unsigned long lastReleaseTime = 0;

void setup()
{
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);

    digitalWrite(LED_PIN, LOW);
}

void loop()
{
    buttonState = digitalRead(BUTTON_PIN);

    // Detect button press
    if (lastButtonState == HIGH && buttonState == LOW)
    {
        pressStartTime = millis();
        longPressDetected = false;
    }

    // Detect long press
    if (buttonState == LOW && !longPressDetected)
    {
        if (millis() - pressStartTime >= LONG_PRESS_TIME)
        {
            longPressDetected = true;
            pressCount = 0;

            // Blink LED 10 times
            for (int i = 0; i < 10; i++)
            {
                digitalWrite(LED_PIN, HIGH);
                delay(200);

                digitalWrite(LED_PIN, LOW);
                delay(200);
            }
        }
    }

    // Detect button release
    if (lastButtonState == LOW && buttonState == HIGH)
    {
        if (!longPressDetected)
        {
            pressCount++;
            lastReleaseTime = millis();
        }
    }

    // Process single, double and triple presses
    if (pressCount > 0 &&
        millis() - lastReleaseTime > DOUBLE_PRESS_TIME)
    {
        if (pressCount == 1)
        {
            // Single press: LED ON
            digitalWrite(LED_PIN, HIGH);
        }
        else if (pressCount == 2)
        {
            // Double press: LED OFF
            digitalWrite(LED_PIN, LOW);
        }
        else if (pressCount >= 3)
        {
            // Triple press: LED ON for 3 seconds
            digitalWrite(LED_PIN, HIGH);
            delay(3000);
            digitalWrite(LED_PIN, LOW);
        }

        pressCount = 0;
    }

    lastButtonState = buttonState;

    delay(10);
}
