
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>



LiquidCrystal_I2C lcd(0x27, 16, 2);

bool intrusionDetected = false;

void setup()
{
    Serial.begin(115200);

    // Configure IR pins
    pinMode(IR_TRANSMITTER, OUTPUT);
    pinMode(IR_RECEIVER, INPUT);

    // Configure speaker
    pinMode(SPEAKER_PIN, OUTPUT);

    // Generate 38 kHz IR signal
    analogWriteResolution(8);
    analogWritePinFrequency(IR_TRANSMITTER, 38000);

    // Initialize LCD
    Wire.setPins(LCD_SDA, LCD_SCL);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("TRIPWIRE SYSTEM");

    lcd.setCursor(0, 1);
    lcd.print("INITIALIZING...");

    delay(2000);

    lcd.clear();

    Serial.println("Tripwire Security System Started");
}

void loop()
{
    // Send IR pulses
    analogWrite(IR_TRANSMITTER, 128);
    delay(10);

    analogWrite(IR_TRANSMITTER, 0);
    delay(10);

    // Read IR receiver
    int receiverValue = digitalRead(IR_RECEIVER);

    // Detect interruption
    if (receiverValue == LOW)
    {
        intrusionDetected = false;
    }
    else
    {
        intrusionDetected = true;
    }

    if (intrusionDetected)
    {
        lcd.setCursor(0, 0);
        lcd.print("!! WARNING !!   ");

        lcd.setCursor(0, 1);
        lcd.print("INTRUDER ALERT  ");

        tone(SPEAKER_PIN, 1000);

        Serial.println("INTRUDER DETECTED!");
    }
    else
    {
        lcd.setCursor(0, 0);
        lcd.print("TRIPWIRE SYSTEM ");

        lcd.setCursor(0, 1);
        lcd.print("AREA SECURE     ");

        noTone(SPEAKER_PIN);

        Serial.println("AREA SECURE");
    }

    delay(200);
}
