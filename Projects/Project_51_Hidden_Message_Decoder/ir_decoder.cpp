
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- IR RECEIVER ----------------
#define IR_PIN P1_06

// ---------------- LCD ----------------
#define LCD_SDA P1_12
#define LCD_SCL P1_11

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- IR CODES ----------------
const uint64_t POWER_CODE = 0x16214EF38C7ULL;
const uint64_t VOL_UP_CODE = 0x16214EFF807ULL;
const uint64_t VOL_DOWN_CODE = 0x16214EF7887ULL;

// ---------------- TIMING ----------------
unsigned int timings[100];

void setup()
{
    Serial.begin(115200);

    pinMode(IR_PIN, INPUT_PULLUP);

    Wire.setPins(LCD_SDA, LCD_SCL);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("IR Decoder");
    lcd.setCursor(0, 1);
    lcd.print("Ready!");

    Serial.println("IR Decoder Ready");

    delay(1500);

    lcd.clear();
    lcd.print("Press Remote");
}

void loop()
{
    if (digitalRead(IR_PIN) == LOW)
    {
        int pulseCount = 0;

        int previousState = LOW;

        unsigned long lastChange = micros();
        unsigned long lastActivity = micros();

        // Capture signal transitions
        while (pulseCount < 100)
        {
            int currentState = digitalRead(IR_PIN);
            unsigned long now = micros();

            if (currentState != previousState)
            {
                timings[pulseCount++] = now - lastChange;

                lastChange = now;
                lastActivity = now;
                previousState = currentState;
            }

            if (now - lastActivity > 15000)
                break;
        }

        // Expected: 87 transitions
        if (pulseCount == 87)
        {
            // Validate header
            if (timings[0] > 8000 &&
                timings[0] < 11000 &&
                timings[1] > 3500 &&
                timings[1] < 5000)
            {
                uint64_t receivedCode = 0;

                // Decode 42 data bits
                for (int i = 3; i <= 85; i += 2)
                {
                    receivedCode <<= 1;

                    if (timings[i] > 700)
                        receivedCode |= 1;
                }

                Serial.print("IR Code: 0x");
                char codeBuffer[20];

                sprintf(codeBuffer, "%llX", (unsigned long long)receivedCode);

                Serial.println(codeBuffer);

                lcd.clear();

                if (receivedCode == POWER_CODE)
                {
                    lcd.setCursor(0, 0);
                    lcd.print("SYSTEM ON");

                    Serial.println("POWER PRESSED");
                }
                else if (receivedCode == VOL_UP_CODE)
                {
                    lcd.setCursor(0, 0);
                    lcd.print("INCREASE");

                    Serial.println("VOLUME UP");
                }
                else if (receivedCode == VOL_DOWN_CODE)
                {
                    lcd.setCursor(0, 0);
                    lcd.print("DECREASE");

                    Serial.println("VOLUME DOWN");
                }
                else
                {
                    lcd.setCursor(0, 0);
                    lcd.print("Unknown Button");

                    Serial.println("UNKNOWN CODE");
                }
            }
        }

        delay(400);
    }
}
