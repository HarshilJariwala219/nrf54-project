
#include <Arduino.h>


#define DARK_THRESHOLD 550
#define LIGHT_THRESHOLD 400

bool darknessDetected = false;

void setup()
{
    Serial.begin(115200);

    pinMode(LDR_PIN, INPUT);
    pinMode(SPEAKER_PIN, OUTPUT);

    Serial.println("Light Responsive Buzzer Started");
}

void loop()
{
    int lightValue = analogRead(LDR_PIN);

    Serial.print("LDR Value: ");
    Serial.println(lightValue);

    // Detect darkness
    if (lightValue >= DARK_THRESHOLD)
    {
        darknessDetected = true;
    }
    // Detect sufficient light
    else if (lightValue <= LIGHT_THRESHOLD)
    {
        darknessDetected = false;
    }

    if (darknessDetected)
    {
        Serial.println("DARKNESS DETECTED!");
        tone(SPEAKER_PIN, 1000);
    }
    else
    {
        Serial.println("LIGHT DETECTED");
        noTone(SPEAKER_PIN);
    }

    delay(200);
}
