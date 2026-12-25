
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- LCD ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define LCD_SDA FW_PIN(1, 12)
#define LCD_SCL FW_PIN(1, 11)

// ---------------- SENSOR PINS ----------------
#define TAP_SENSOR_PIN FW_PIN(1, 13)
#define LDR_PIN        FW_PIN(1, 14)

// ---------------- SERVO PIN ----------------
#define SERVO_PIN FW_PIN(1, 6)

// ---------------- LDR SETTINGS ----------------
#define SHADOW_THRESHOLD 500

// ---------------- RHYTHM SETTINGS ----------------
#define DEBOUNCE_DELAY 120
#define RHYTHM_TIMEOUT 10000

#define FIRST_INTERVAL  1000
#define SECOND_INTERVAL 1500
#define TOLERANCE       250

// ---------------- SERVO SETTINGS ----------------
#define SERVO_LOCKED   3606
#define SERVO_UNLOCKED 7206

#define DOOR_OPEN_TIME 3000

// ---------------- VARIABLES ----------------
unsigned long lastTapTime = 0;
unsigned long firstTapTime = 0;
unsigned long secondTapTime = 0;
unsigned long lastStatusPrint = 0;
unsigned long doorOpenTime = 0;

int previousState = HIGH;
int tapCount = 0;

bool previousShadowState = false;
bool doorOpen = false;

// ---------------- LCD FUNCTION ----------------
void showLCD(const char* line1, const char* line2)
{
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print(line1);

    lcd.setCursor(0, 1);
    lcd.print(line2);
}

// ---------------- RESET RHYTHM ----------------
void resetRhythm()
{
    tapCount = 0;
    firstTapTime = 0;
    secondTapTime = 0;

    Serial.println("RHYTHM RESET! TRY AGAIN.");

    showLCD("WRONG RHYTHM", "TRY AGAIN");
}

// ---------------- UNLOCK DOOR ----------------
void unlockDoor()
{
    Serial.println("--------------------");
    Serial.println("ACCESS GRANTED!");
    Serial.println("CORRECT RHYTHM!");
    Serial.println("DOOR UNLOCKING!");
    Serial.println("--------------------");

    showLCD("ACCESS GRANTED", "DOOR UNLOCKING");

    analogWrite(SERVO_PIN, SERVO_UNLOCKED);

    doorOpen = true;
    doorOpenTime = millis();
}

// ---------------- SETUP ----------------
void setup()
{
    Serial.begin(115200);

    // Initialize LCD
    Wire.setPins(LCD_SDA, LCD_SCL);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    // Initialize sensors
    pinMode(TAP_SENSOR_PIN, INPUT_PULLUP);
    pinMode(LDR_PIN, INPUT);

    // Initialize servo
    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    analogWrite(SERVO_PIN, SERVO_LOCKED);

    previousState = digitalRead(TAP_SENSOR_PIN);

    Serial.println();
    Serial.println("PROJECT 64: RHYTHM LOCK");
    Serial.println("Create a shadow and tap the secret rhythm.");
    Serial.println("--------------------------------");

    showLCD("PROJECT 64", "RHYTHM LOCK");
}

// ---------------- MAIN LOOP ----------------
void loop()
{
    unsigned long currentTime = millis();

    // 1. SYSTEM HEARTBEAT
    if (currentTime - lastStatusPrint >= 1000)
    {
        Serial.println("SYSTEM RUNNING...");
        lastStatusPrint = currentTime;
    }

    // 2. AUTOMATIC DOOR LOCK
    if (doorOpen &&
        currentTime - doorOpenTime >= DOOR_OPEN_TIME)
    {
        analogWrite(SERVO_PIN, SERVO_LOCKED);

        doorOpen = false;

        Serial.println("DOOR LOCKED!");

        showLCD("DOOR LOCKED", "SYSTEM READY");
    }

    // 3. READ LDR
    int ldrValue = analogRead(LDR_PIN);

    bool shadowDetected =
        (ldrValue > 0 && ldrValue > SHADOW_THRESHOLD);

    // 4. SHADOW STATUS
    if (shadowDetected != previousShadowState)
    {
        previousShadowState = shadowDetected;

        if (shadowDetected)
        {
            Serial.println("SHADOW DETECTED!");

            if (!doorOpen)
                showLCD("SHADOW DETECTED", "TAP THE RHYTHM");
        }
        else
        {
            Serial.println("SHADOW REMOVED!");

            if (!doorOpen)
                showLCD("SHADOW REMOVED", "CREATE SHADOW");
        }
    }

    // Don't accept new taps while door is unlocked
    if (doorOpen)
    {
        previousState = digitalRead(TAP_SENSOR_PIN);
        delay(10);
        return;
    }

    // 5. RHYTHM TIMEOUT
    if (tapCount > 0 &&
        currentTime - lastTapTime > RHYTHM_TIMEOUT)
    {
        Serial.println("TIMEOUT!");
        resetRhythm();
    }

    // 6. READ TAP SENSOR
    int currentState = digitalRead(TAP_SENSOR_PIN);

    if (currentState != previousState)
    {
        Serial.print("TAP RAW STATE: ");
        Serial.println(currentState);
    }

    // Detect HIGH-to-LOW transition
    if (currentState == LOW && previousState == HIGH)
    {
        if (currentTime - lastTapTime >= DEBOUNCE_DELAY)
        {
            lastTapTime = currentTime;

            Serial.println("TAP DETECTED!");

            // Shadow is compulsory
            if (!shadowDetected)
            {
                Serial.println("SHADOW REQUIRED!");

                resetRhythm();
            }
            else
            {
                tapCount++;

                // FIRST TAP
                if (tapCount == 1)
                {
                    firstTapTime = currentTime;

                    Serial.println("FIRST TAP DONE!");

                    showLCD("FIRST TAP DONE", "TAPS: 1/3");
                }

                // SECOND TAP
                else if (tapCount == 2)
                {
                    unsigned long interval =
                        currentTime - firstTapTime;

                    Serial.print("First interval: ");
                    Serial.print(interval);
                    Serial.println(" ms");

                    if (abs((long)interval - FIRST_INTERVAL)
                        <= TOLERANCE)
                    {
                        secondTapTime = currentTime;

                        Serial.println("SECOND TAP DONE!");

                        showLCD("SECOND TAP DONE", "TAPS: 2/3");
                    }
                    else
                    {
                        Serial.println("WRONG SECOND TAP!");

                        resetRhythm();
                    }
                }

                // THIRD TAP
                else if (tapCount == 3)
                {
                    unsigned long interval =
                        currentTime - secondTapTime;

                    Serial.print("Second interval: ");
                    Serial.print(interval);
                    Serial.println(" ms");

                    if (abs((long)interval - SECOND_INTERVAL)
                        <= TOLERANCE)
                    {
                        Serial.println("THIRD TAP DONE!");

                        showLCD("THIRD TAP DONE", "ACCESS CHECK");

                        unlockDoor();

                        tapCount = 0;
                        firstTapTime = 0;
                        secondTapTime = 0;
                    }
                    else
                    {
                        Serial.println("WRONG THIRD TAP!");

                        resetRhythm();
                    }
                }
            }
        }
    }

    previousState = currentState;

    delay(10);
}
