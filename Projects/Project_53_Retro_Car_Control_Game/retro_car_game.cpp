
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>



LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- GAME VARIABLES ----------------
int lastCLK;

int speedLevel = 1;

int carRow = 0;          // 0 = Top, 1 = Bottom

int obstacleRow = 1;
int obstaclePosition = 15;

int score = 0;

bool gameOver = false;

// ---------------- BUTTON VARIABLES ----------------
int rawButtonState = HIGH;
int stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 200;

unsigned long buttonPressStartTime = 0;

bool buttonPressed = false;
bool longPressHandled = false;

const unsigned long longPressDuration = 2000;

// ---------------- OBSTACLE TIMER ----------------
unsigned long lastObstacleTime = 0;

// ==================================================
// DISPLAY GAME
// ==================================================

void displayGame()
{
    lcd.clear();

    // Display car at column 1
    lcd.setCursor(1, carRow);
    lcd.print("C");

    // Display obstacle
    if (obstaclePosition >= 0 && obstaclePosition < 16)
    {
        lcd.setCursor(obstaclePosition, obstacleRow);
        lcd.print("X");
    }
}

// ==================================================
// GAME OVER
// ==================================================

void endGame()
{
    gameOver = true;

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("GAME OVER!");

    lcd.setCursor(0, 1);
    lcd.print("Final: ");
    lcd.print(score);

    // Collision sound
    tone(SPEAKER_PIN, 1000, 500);

    Serial.println("GAME OVER");
    Serial.print("Final Score: ");
    Serial.println(score);
}

// ==================================================
// SETUP
// ==================================================

void setup()
{
    Serial.begin(115200);

    pinMode(CLK_PIN, INPUT_PULLUP);
    pinMode(DT_PIN, INPUT_PULLUP);
    pinMode(SW_PIN, INPUT_PULLUP);

    pinMode(SPEAKER_PIN, OUTPUT);

    lastCLK = digitalRead(CLK_PIN);

    Wire.setPins(LCD_SDA, LCD_SCL);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("Retro Car Game");

    lcd.setCursor(0, 1);
    lcd.print("Get Ready!");

    delay(1500);

    displayGame();

    lastObstacleTime = millis();

    Serial.println("Retro Car Game Started");
}

// ==================================================
// MAIN LOOP
// ==================================================

void loop()
{
    // Stop running the game after collision
    if (gameOver)
    {
        return;
    }

    // ----------------------------------------------
    // 1. ENCODER SPEED CONTROL
    // ----------------------------------------------

    int currentCLK = digitalRead(CLK_PIN);

    if (currentCLK != lastCLK)
    {
        if (digitalRead(DT_PIN) != currentCLK)
        {
            speedLevel++;
        }
        else
        {
            speedLevel--;
        }

        // Speed limits
        if (speedLevel > 5)
        {
            speedLevel = 5;
        }

        if (speedLevel < 1)
        {
            speedLevel = 1;
        }

        lastCLK = currentCLK;

        Serial.print("Speed Level: ");
        Serial.println(speedLevel);

        delay(2);
    }

    // ----------------------------------------------
    // 2. BUTTON DEBOUNCING
    // ----------------------------------------------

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

            // Button pressed
            if (stableButtonState == LOW)
            {
                buttonPressed = true;
                longPressHandled = false;

                buttonPressStartTime = millis();
            }

            // Button released
            else
            {
                if (buttonPressed)
                {
                    // Short press: switch lanes
                    if (!longPressHandled)
                    {
                        carRow = 1 - carRow;

                        Serial.println("Short Press: Lane Changed");

                        displayGame();
                    }

                    buttonPressed = false;
                }
            }
        }
    }

    // ----------------------------------------------
    // 3. LONG PRESS DETECTION (2 SECONDS)
    // ----------------------------------------------

    if (buttonPressed && !longPressHandled)
    {
        if (millis() - buttonPressStartTime >= longPressDuration)
        {
            // Move directly to bottom row
            carRow = 1;

            longPressHandled = true;

            Serial.println("Long Press: Moved to Bottom Row");

            displayGame();
        }
    }

    // ----------------------------------------------
    // 4. OBSTACLE SPEED CONTROL
    // ----------------------------------------------

    unsigned long obstacleInterval = 1000 - (speedLevel * 150);

    // ----------------------------------------------
    // 5. MOVE OBSTACLE
    // ----------------------------------------------

    if (millis() - lastObstacleTime >= obstacleInterval)
    {
        lastObstacleTime = millis();

        obstaclePosition--;

        // ------------------------------------------
        // 6. COLLISION DETECTION
        // ------------------------------------------

        if (obstaclePosition == 1 && obstacleRow == carRow)
        {
            endGame();
            return;
        }

        // ------------------------------------------
        // 7. OBSTACLE PASSED THE CAR
        // ------------------------------------------

        if (obstaclePosition < 0)
        {
            score++;

            obstaclePosition = 15;

            // Choose a new obstacle lane
            obstacleRow = random(0, 2);

            Serial.print("Score: ");
            Serial.println(score);
        }

        // Refresh LCD
        displayGame();
    }
}
