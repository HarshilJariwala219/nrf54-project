#include <Arduino.h>
#include <ctype.h>
#include <string.h>

#define LED_PIN P1_06

char command[10];
int commandPosition = 0;

void setup()
{
    pinMode(LED_PIN, OUTPUT);

    Serial.begin(115200);

    Serial.println("===== RGB MOOD CUBE =====");
    Serial.println("Type ON or OFF");
}

void loop()
{
    while (Serial.available() > 0)
    {
        char received = Serial.read();

        if (received == '\n' || received == '\r')
        {
            command[commandPosition] = '\0';

            if (strcmp(command, "ON") == 0)
            {
                digitalWrite(LED_PIN, HIGH);
                Serial.println("LED ON");
            }
            else if (strcmp(command, "OFF") == 0)
            {
                digitalWrite(LED_PIN, LOW);
                Serial.println("LED OFF");
            }
            else if (commandPosition > 0)
            {
                Serial.println("Invalid command!");
                Serial.println("Type ON or OFF");
            }

            commandPosition = 0;
        }
        else if (commandPosition < sizeof(command) - 1)
        {
            command[commandPosition++] = toupper(received);
        }
    }
}