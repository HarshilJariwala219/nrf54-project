
#include <Arduino.h>


void setup()
{
    Serial.begin(115200);

    pinMode(HEARTBEAT_PIN, INPUT);

    Serial.println("Heartbeat Sensor Test Started");
}

void loop()
{
    int heartbeatValue = analogRead(HEARTBEAT_PIN);

    Serial.println(heartbeatValue);

    delay(10);
}
