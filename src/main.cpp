#include <Arduino.h>

#define HALL_PIN P1_06

void setup()
{
    Serial.begin(115200);
    analogReadResolution(10);
}
// Updated my nRF54 project using VS Codegit status
// Developing sensor functionality in feature-sensor branch

void loop()
{
    int value = analogRead(HALL_PIN);

    float voltage = value * 3.3 / 1023.0;

    Serial.print("ADC: ");
    Serial.print(value);

    Serial.print(" | Voltage: ");
    Serial.println(voltage, 3);

    delay(500);
}