
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Word list
const char *words[] = {
    "BRAVE",
    "CURIOUS",
    "HONEST",
    "WISDOM",
    "RESILIENT",
    "KINDNESS"
};

const char *meanings[] = {
    "Showing courage",
    "Eager to learn",
    "Always truthful",
    "Good judgment",
    "Recovering well",
    "Being caring"
};

const int totalWords = 6;

int currentWord = 0;

// Tilt detection
int lastReading = HIGH;
int stableReading = HIGH;

unsigned long changeTime = 0;

void displayWord()
{
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print(words[currentWord]);

    lcd.setCursor(0, 1);
    lcd.print(meanings[currentWord]);
}

void setup()
{
    Wire.setPins(LCD_SDA, LCD_SCL);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    pinMode(TILT_PIN, INPUT_PULLUP);

    displayWord();

    lastReading = digitalRead(TILT_PIN);
    stableReading = lastReading;

    changeTime = millis();
}

void loop()
{
    int reading = digitalRead(TILT_PIN);

    if (reading != lastReading)
    {
        changeTime = millis();
        lastReading = reading;
    }

    if (millis() - changeTime >= 100)
    {
        if (reading != stableReading)
        {
            stableReading = reading;

            // Change word when tilt is detected
            if (stableReading == LOW)
            {
                currentWord++;

                if (currentWord >= totalWords)
                {
                    currentWord = 0;
                }

                displayWord();
            }
        }
    }
}
