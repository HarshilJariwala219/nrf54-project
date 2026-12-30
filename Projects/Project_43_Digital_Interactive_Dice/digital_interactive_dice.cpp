
#include <Arduino.h>



bool lastButtonState = HIGH;

// Set RGB LED colour
void setColor(bool red, bool green, bool blue)
{
    digitalWrite(RED_PIN, red);
    digitalWrite(GREEN_PIN, green);
    digitalWrite(BLUE_PIN, blue);
}

// Turn off LED
void turnOffLED()
{
    setColor(LOW, LOW, LOW);
}

// Display dice result and print colour
void showDiceResult(int number)
{
    switch (number)
    {
        case 1:
            setColor(HIGH, LOW, LOW);
            Serial.println("Dice: 1 | Colour: RED");
            break;

        case 2:
            setColor(LOW, HIGH, LOW);
            Serial.println("Dice: 2 | Colour: GREEN");
            break;

        case 3:
            setColor(LOW, LOW, HIGH);
            Serial.println("Dice: 3 | Colour: BLUE");
            break;

        case 4:
            setColor(HIGH, HIGH, LOW);
            Serial.println("Dice: 4 | Colour: YELLOW");
            break;

        case 5:
            setColor(HIGH, LOW, HIGH);
            Serial.println("Dice: 5 | Colour: MAGENTA");
            break;

        case 6:
            setColor(LOW, HIGH, HIGH);
            Serial.println("Dice: 6 | Colour: CYAN");
            break;
    }
}

// Dice rolling animation
void rollDice()
{
    Serial.println("Rolling Dice...");

    int diceNumber = random(1, 7);

    for (int i = 0; i < 10; i++)
    {
        setColor(HIGH, LOW, LOW);
        delay(100);

        setColor(LOW, HIGH, LOW);
        delay(100);

        setColor(LOW, LOW, HIGH);
        delay(100);
    }

    showDiceResult(diceNumber);

    delay(2000);

    turnOffLED();

    Serial.println("--------------------");
}

void setup()
{
    Serial.begin(115200);

    pinMode(RED_PIN, OUTPUT);
    pinMode(GREEN_PIN, OUTPUT);
    pinMode(BLUE_PIN, OUTPUT);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    turnOffLED();

    randomSeed(micros());

    Serial.println("DIGITAL INTERACTIVE DICE");
    Serial.println("-----------------------");
}

void loop()
{
    bool buttonState = digitalRead(BUTTON_PIN);

    if (lastButtonState == HIGH && buttonState == LOW)
    {
        delay(30);

        if (digitalRead(BUTTON_PIN) == LOW)
        {
            rollDice();
        }
    }

    lastButtonState = buttonState;
}
