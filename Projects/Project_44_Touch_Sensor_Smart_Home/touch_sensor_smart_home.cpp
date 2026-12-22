#include <Arduino.h>



bool systemON = false;
int lastTouchState = LOW;

void setup()
{
    pinMode(TOUCH_PIN, INPUT);

    pinMode(RED_LED, OUTPUT);
    pinMode(GREEN_LED, OUTPUT);
    pinMode(SPEAKER_PIN, OUTPUT);

    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    Serial.begin(115200);

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(SPEAKER_PIN, LOW);

    analogWrite(SERVO_PIN, 3606);

    Serial.println("Smart Home Automation Started");
    Serial.println("SYSTEM OFF");
}

void loop()
{
    int touchState = digitalRead(TOUCH_PIN);

    if (touchState == HIGH && lastTouchState == LOW)
    {
        delay(30);

        if (digitalRead(TOUCH_PIN) == HIGH)
        {
            systemON = !systemON;

            if (systemON)
            {
                digitalWrite(RED_LED, LOW);
                digitalWrite(GREEN_LED, HIGH);

                analogWrite(SERVO_PIN, 7206);

                Serial.println("SYSTEM ON");
                Serial.println("Servo: 90 degrees");
            }
            else
            {
                digitalWrite(RED_LED, HIGH);
                digitalWrite(GREEN_LED, LOW);

                analogWrite(SERVO_PIN, 3606);

                Serial.println("SYSTEM OFF");
                Serial.println("Servo: 0 degrees");
            }

            for (int i = 0; i < 100; i++)
            {
                digitalWrite(SPEAKER_PIN, HIGH);
                delayMicroseconds(500);

                digitalWrite(SPEAKER_PIN, LOW);
                delayMicroseconds(500);
            }
        }
    }

    lastTouchState = touchState;
}