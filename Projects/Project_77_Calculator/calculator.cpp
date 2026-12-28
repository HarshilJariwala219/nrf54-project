
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Keypad configuration
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] =
{
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

// Keypad pin connections
byte rowPins[ROWS] =
{
    P0_00, P0_01, P0_02, P0_03
};

byte colPins[COLS] =
{
    P0_04, P1_07, P1_08, P1_09
};

// Create keypad object
Keypad keypad = Keypad(
    makeKeymap(keys),
    rowPins,
    colPins,
    ROWS,
    COLS
);

// Calculator variables
double firstNumber = 0;
double secondNumber = 0;
double result = 0;
double currentNumber = 0;

char operation = '\0';

bool enteringSecondNumber = false;
bool resultShown = false;

// Display calculator values
void displayCalculator()
{
    lcd.clear();

    if (operation == '\0')
    {
        lcd.setCursor(0, 0);
        lcd.print("Enter Number:");

        lcd.setCursor(0, 1);
        lcd.print(currentNumber, 0);
    }
    else
    {
        lcd.setCursor(0, 0);
        lcd.print(firstNumber, 0);

        if (operation == 'A') lcd.print(" +");
        if (operation == 'B') lcd.print(" -");
        if (operation == 'C') lcd.print(" *");
        if (operation == 'D') lcd.print(" /");

        lcd.setCursor(0, 1);
        lcd.print(currentNumber, 0);
    }
}

// Clear calculator
void clearCalculator()
{
    firstNumber = 0;
    secondNumber = 0;
    result = 0;
    currentNumber = 0;

    operation = '\0';

    enteringSecondNumber = false;
    resultShown = false;

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("CALCULATOR");

    lcd.setCursor(0, 1);
    lcd.print("Enter Number");
}

void setup()
{
    // Initialize I2C pins
    Wire.setPins(P1_12, P1_11);
    Wire.begin();

    // Initialize LCD
    lcd.init();
    lcd.backlight();

    clearCalculator();
}

void loop()
{
    char key = keypad.getKey();

    if (key)
    {
        // Clear operation
        if (key == '*')
        {
            clearCalculator();
            return;
        }

        // Number input
        if (key >= '0' && key <= '9')
        {
            if (resultShown)
            {
                clearCalculator();
            }

            currentNumber = currentNumber * 10 + (key - '0');

            displayCalculator();
        }

        // Select arithmetic operation
        else if (key == 'A' || key == 'B' ||
                 key == 'C' || key == 'D')
        {
            if (operation == '\0' && !resultShown)
            {
                firstNumber = currentNumber;
                operation = key;

                currentNumber = 0;
                enteringSecondNumber = true;

                displayCalculator();
            }
        }

        // Calculate result
        else if (key == '#')
        {
            if (operation != '\0' && enteringSecondNumber)
            {
                secondNumber = currentNumber;

                bool valid = true;

                switch (operation)
                {
                    case 'A':
                        result = firstNumber + secondNumber;
                        break;

                    case 'B':
                        result = firstNumber - secondNumber;
                        break;

                    case 'C':
                        result = firstNumber * secondNumber;
                        break;

                    case 'D':
                        if (secondNumber != 0)
                        {
                            result = firstNumber / secondNumber;
                        }
                        else
                        {
                            valid = false;
                        }
                        break;
                }

                lcd.clear();

                if (valid)
                {
                    lcd.setCursor(0, 0);
                    lcd.print("RESULT:");

                    lcd.setCursor(0, 1);
                    lcd.print(result, 2);

                    currentNumber = result;
                    resultShown = true;
                    enteringSecondNumber = false;
                }
                else
                {
                    lcd.setCursor(0, 0);
                    lcd.print("ERROR!");

                    lcd.setCursor(0, 1);
                    lcd.print("Divide by zero");

                    resultShown = true;
                    enteringSecondNumber = false;
                }
            }
        }
    }
}
