#include <Arduino.h>
#include <EEPROM.h>

const char message[] = "hello!";

const int DATA_ADDRESS = 0;
const int MARKER_ADDRESS = 20;

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("INTERNAL RRAM TEST");

    // Initialize the internal RRAM EEPROM interface
    if (!EEPROM.begin(1024))
    {
        Serial.println("EEPROM INITIALIZATION FAILED");
        return;
    }

    Serial.println("EEPROM INITIALIZED");

    // Check whether our test message was previously saved
    if (EEPROM.read(MARKER_ADDRESS) != 0xA5)
    {
        Serial.println("FIRST RUN: SAVING DATA");

        // Write hello! including the null terminator
        for (int i = 0; i < sizeof(message); i++)
        {
            EEPROM.write(DATA_ADDRESS + i, message[i]);
        }

        // Store a marker to identify the saved data
        EEPROM.write(MARKER_ADDRESS, 0xA5);

        // Permanently save the changes to RRAM
        if (!EEPROM.commit())
        {
            Serial.println("RRAM SAVE FAILED");
            return;
        }

        Serial.println("DATA SAVED SUCCESSFULLY");
    }
    else
    {
        Serial.println("EXISTING DATA FOUND");
    }

    // Read the stored message
    char readBack[sizeof(message)];

    for (int i = 0; i < sizeof(message); i++)
    {
        readBack[i] = EEPROM.read(DATA_ADDRESS + i);
    }

    Serial.print("READ BACK: ");
    Serial.println(readBack);

    Serial.println("RRAM TEST FINISHED");
}

void loop()
{
}