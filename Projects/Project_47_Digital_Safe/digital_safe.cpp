
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// ---------------- LCD ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- KEYPAD ----------------
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {
    FW_PIN(0, 0),
    FW_PIN(0, 1),
    FW_PIN(0, 2),
    FW_PIN(0, 3)
};

byte colPins[COLS] = {
    FW_PIN(0, 4),
    FW_PIN(1, 7),
    FW_PIN(1, 8),
    FW_PIN(1, 9)
};

Keypad keypad = Keypad(
    makeKeymap(keys),
    rowPins,
    colPins,
    ROWS,
    COLS
);

// ---------------- PASSWORD ----------------
String password = "";
String correctPassword = "2356";

// ---------------- SERVO ----------------
int LOCK_POSITION = 3606;
int OPEN_POSITION = 7206;

bool doorOpen = false;
unsigned long openTime = 0;

// ---------------- SPEAKER ----------------
// Uses SPEAKER_PIN from Harshil_54l.h

// ---------------- TILT SENSOR ----------------
// Uses TILT_PIN from Harshil_54l.h

int oldReading;
int stableReading = HIGH;

unsigned long changeTime = 0;

bool tamperActive = false;

// ---------------- SETUP ----------------
void setup()
{
    Wire.setPins(LCD_SDA, LCD_SCL);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    pinMode(SPEAKER_PIN, OUTPUT);
    pinMode(TILT_PIN, INPUT_PULLUP);

    // Servo setup
    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    // Lock the door initially
    analogWrite(SERVO_PIN, LOCK_POSITION);

    oldReading = digitalRead(TILT_PIN);
    changeTime = millis();

    lcd.setCursor(0, 0);
    lcd.print("DIGITAL SAFE");

    lcd.setCursor(0, 1);
    lcd.print("DOOR LOCK SYSTEM");

    delay(1500);

    lcd.clear();
    lcd.print("ENTER PASSWORD");
}

// ---------------- LOOP ----------------
void loop()
{
    // -------- TILT SENSOR CHECK --------

    int reading = digitalRead(TILT_PIN);

    if (reading != oldReading)
    {
        changeTime = millis();
        oldReading = reading;
    }

    // Wait for stable sensor reading
    if (millis() - changeTime >= 500)
    {
        if (reading != stableReading)
        {
            stableReading = reading;

            // Tilt detected
            if (stableReading == LOW && doorOpen == false)
            {
                tamperActive = true;

                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("TAMPER DETECTED");

                lcd.setCursor(0, 1);
                lcd.print("ALARM ACTIVE");

                tone(SPEAKER_PIN, 1500);

            }

            // Sensor returned to normal
            else if (stableReading == HIGH)
            {
                if (tamperActive)
                {
                    tamperActive = false;

                    noTone(SPEAKER_PIN);

                    lcd.clear();
                    lcd.print("ENTER PASSWORD");
                }
            }
        }
    }

    // -------- AUTOMATIC DOOR CLOSING --------

    if (doorOpen == true)
    {
        if (millis() - openTime >= 5000)
        {
            analogWrite(SERVO_PIN, LOCK_POSITION);

            doorOpen = false;

            noTone(SPEAKER_PIN);

            lcd.clear();
            lcd.print("DOOR CLOSED");

            tone(SPEAKER_PIN, 1000);
            delay(300);
            noTone(SPEAKER_PIN);

            Serial.println("DOOR CLOSED");

            delay(1000);

            lcd.clear();
            lcd.print("ENTER PASSWORD");
        }
    }

    // Do not accept password while tamper alarm is active
    if (tamperActive)
    {
        return;
    }

    // -------- KEYPAD CHECK --------

    char key = keypad.getKey();

    if (key != NO_KEY)
    {
        // Clear password using *
        if (key == '*')
        {
            password = "";

            lcd.clear();
            lcd.print("ENTER PASSWORD");
        }

        // Check password using #
        else if (key == '#')
        {
            if (password == correctPassword)
            {
                // Correct password
                lcd.clear();

                lcd.setCursor(0, 0);
                lcd.print("DOOR OPEN");

                lcd.setCursor(0, 1);
                lcd.print("WELCOME");

                analogWrite(SERVO_PIN, OPEN_POSITION);

                doorOpen = true;
                openTime = millis();

                // Opening sound
                tone(SPEAKER_PIN, 1500);
                delay(300);
                noTone(SPEAKER_PIN);

                delay(100);

                tone(SPEAKER_PIN, 2000);
                delay(300);
                noTone(SPEAKER_PIN);

                Serial.println("DOOR OPEN");
            }

            else
            {
                // Wrong password
                lcd.clear();

                lcd.setCursor(0, 0);
                lcd.print("WRONG PASSWORD");

                lcd.setCursor(0, 1);
                lcd.print("TRY AGAIN");

                tone(SPEAKER_PIN, 500);
                delay(500);
                noTone(SPEAKER_PIN);

                Serial.println("WRONG PASSWORD");

                delay(1000);

                lcd.clear();
                lcd.print("ENTER PASSWORD");
            }

            password = "";
        }

        // Enter password digits
        else if (key >= '0' && key <= '9')
        {
            if (password.length() < 4 && doorOpen == false)
            {
                password += key;

                lcd.setCursor(0, 1);
                lcd.print("                ");

                lcd.setCursor(0, 1);

                for (int i = 0; i < password.length(); i++)
                {
                    lcd.print("*");
                }
            }
        }
    }
}
