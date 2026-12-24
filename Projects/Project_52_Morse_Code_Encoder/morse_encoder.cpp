
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Characters A-Z and 0-9
const char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
const int totalCharacters = sizeof(characters) - 1;

const char* morseCodes[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.",
    "--.", "....", "..", ".---", "-.-", ".-..",
    "--", "-.", "---", ".--.", "--.-", ".-.",
    "...", "-", "..-", "...-", ".--", "-..-",
    "-.--", "--..",
    "-----", ".----", "..---", "...--", "....-",
    ".....", "-....", "--...", "---..", "----."
};

int selectedIndex = 0;
int lastCLK;

// Button debounce
int rawButtonState = HIGH;
int stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 200;

// Display selected character
void displayCharacter()
{
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Selected: ");
    lcd.print(characters[selectedIndex]);

    lcd.setCursor(0, 1);
    lcd.print("Press to Send");
}

// Generate Morse code using LEDs
void sendMorseCode(int index)
{
    const char* code = morseCodes[index];

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sending: ");
    lcd.print(characters[index]);

    lcd.setCursor(0, 1);
    lcd.print("Morse: ");
    lcd.print(code);

    Serial.print("Sending ");
    Serial.print(characters[index]);
    Serial.print(" : ");
    Serial.println(code);

    for (int i = 0; code[i] != '\0'; i++)
    {
        if (code[i] == '.')
        {
            digitalWrite(DOT_LED, HIGH);
            delay(200);
            digitalWrite(DOT_LED, LOW);
        }
        else if (code[i] == '-')
        {
            digitalWrite(DASH_LED, HIGH);
            delay(600);
            digitalWrite(DASH_LED, LOW);
        }

        delay(200);
    }

    digitalWrite(DOT_LED, LOW);
    digitalWrite(DASH_LED, LOW);

    delay(600);

    displayCharacter();
}

void setup()
{
    Serial.begin(115200);

    pinMode(CLK_PIN, INPUT_PULLUP);
    pinMode(DT_PIN, INPUT_PULLUP);
    pinMode(SW_PIN, INPUT_PULLUP);

    pinMode(DOT_LED, OUTPUT);
    pinMode(DASH_LED, OUTPUT);

    digitalWrite(DOT_LED, LOW);
    digitalWrite(DASH_LED, LOW);

    lastCLK = digitalRead(CLK_PIN);

    Wire.setPins(LCD_SDA, LCD_SCL);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("Morse Encoder");
    lcd.setCursor(0, 1);
    lcd.print("Select A-Z 0-9");

    delay(1500);

    displayCharacter();

    Serial.println("Morse Encoder Ready");
}

void loop()
{
    // Rotary encoder
    int currentCLK = digitalRead(CLK_PIN);

    if (currentCLK != lastCLK)
    {
        if (digitalRead(DT_PIN) != currentCLK)
            selectedIndex++;
        else
            selectedIndex--;

        if (selectedIndex >= totalCharacters)
            selectedIndex = 0;

        if (selectedIndex < 0)
            selectedIndex = totalCharacters - 1;

        displayCharacter();

        Serial.print("Selected: ");
        Serial.println(characters[selectedIndex]);

        lastCLK = currentCLK;
        delay(2);
    }

    // Button debounce
    int reading = digitalRead(SW_PIN);

    if (reading != rawButtonState)
    {
        rawButtonState = reading;
        lastDebounceTime = millis();
    }

    if (millis() - lastDebounceTime >= debounceDelay)
    {
        if (stableButtonState != rawButtonState)
        {
            stableButtonState = rawButtonState;

            if (stableButtonState == LOW)
            {
                sendMorseCode(selectedIndex);
            }
        }
    }
}
