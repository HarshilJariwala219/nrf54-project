
#include <Arduino.h>

unsigned long magnetStartTime = 0;
unsigned long activationDuration = 0;
unsigned long lastChangeTime = 0;

String morseCode = "";

const unsigned long DOT_DASH_THRESHOLD = 300;
const unsigned long DEBOUNCE_TIME = 30;

int lastRawState = HIGH;
int stableState = HIGH;

// Morse code decoder
String decodeMorse(String code)
{
    if (code.equals(".-"))
        return "A";
    if (code.equals("-..."))
        return "B";
    if (code.equals("-.-."))
        return "C";
    if (code.equals("-.."))
        return "D";
    if (code.equals("."))
        return "E";
    if (code.equals("..-."))
        return "F";
    if (code.equals("--."))
        return "G";
    if (code.equals("...."))
        return "H";
    if (code.equals(".."))
        return "I";
    if (code.equals(".---"))
        return "J";
    if (code.equals("-.-"))
        return "K";
    if (code.equals(".-.."))
        return "L";
    if (code.equals("--"))
        return "M";
    if (code.equals("-."))
        return "N";
    if (code.equals("---"))
        return "O";
    if (code.equals(".--."))
        return "P";
    if (code.equals("--.-"))
        return "Q";
    if (code.equals(".-."))
        return "R";
    if (code.equals("..."))
        return "S";
    if (code.equals("-"))
        return "T";
    if (code.equals("..-"))
        return "U";
    if (code.equals("...-"))
        return "V";
    if (code.equals(".--"))
        return "W";
    if (code.equals("-..-"))
        return "X";
    if (code.equals("-.--"))
        return "Y";
    if (code.equals("--.."))
        return "Z";

    return "UNKNOWN";
}

void setup()
{
    Serial.begin(115200);

    pinMode(REED_PIN, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);

    Serial.println("MORSE CODE TRANSLATOR");
    Serial.println("---------------------");
    Serial.println("Short magnet hold = DOT");
    Serial.println("Long magnet hold = DASH");
    Serial.println("Type done to translate.");
    Serial.println("---------------------");
}

void loop()
{
    // Read command from Serial Monitor
    if (Serial.available() > 0)
    {
        String command = Serial.readStringUntil('\n');

        if (command.equals("done") ||
            command.equals("done\r"))
        {
            if (morseCode.length() > 0)
            {
                String result = decodeMorse(morseCode);

                Serial.print("Decoded Letter: ");
                Serial.println(result);

                morseCode = "";
            }
            else
            {
                Serial.println("No Morse code entered!");
            }
        }
    }

    int currentState = digitalRead(REED_PIN);

    // Detect raw sensor state change
    if (currentState != lastRawState)
    {
        lastChangeTime = millis();
        lastRawState = currentState;
    }

    // Debounce sensor
    if ((millis() - lastChangeTime >= DEBOUNCE_TIME) &&
        (currentState != stableState))
    {
        stableState = currentState;

        // Magnet detected
        if (stableState == LOW)
        {
            magnetStartTime = millis();

            Serial.println("MAGNET DETECTED");
        }

        // Magnet removed
        else
        {
            activationDuration = millis() - magnetStartTime;

            Serial.print("Activation Duration: ");
            Serial.print(activationDuration);
            Serial.println(" ms");

            if (activationDuration < DOT_DASH_THRESHOLD)
            {
                morseCode += ".";
                Serial.println("DOT");
            }
            else
            {
                morseCode += "-";
                Serial.println("DASH");
            }

            // Buzzer feedback
            digitalWrite(BUZZER_PIN, HIGH);
            delay(100);
            digitalWrite(BUZZER_PIN, LOW);

            Serial.print("Morse Code: ");
            Serial.println(morseCode);

            Serial.println("---------------------");
        }
    }
}
