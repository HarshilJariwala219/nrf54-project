
#include <Arduino.h>


// Short beep
void shortBeep(int duration)
{
    digitalWrite(BUZZER_PIN, HIGH);
    delay(duration);

    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
}

// Long beep
void longBeep(int duration)
{
    digitalWrite(BUZZER_PIN, HIGH);
    delay(duration);

    digitalWrite(BUZZER_PIN, LOW);
    delay(150);
}

// Birthday celebration pattern
void happyBirthday()
{
    // First phrase
    shortBeep(300);
    shortBeep(300);
    longBeep(600);
    shortBeep(600);
    longBeep(600);
    longBeep(600);

    delay(300);

    // Second phrase
    shortBeep(300);
    shortBeep(300);
    longBeep(600);
    shortBeep(600);
    longBeep(600);
    longBeep(600);

    delay(300);

    // Third phrase
    shortBeep(300);
    shortBeep(300);
    longBeep(600);
    longBeep(600);
    shortBeep(600);
    longBeep(600);
    longBeep(600);

    delay(300);

    // Final phrase
    shortBeep(300);
    shortBeep(300);
    longBeep(600);
    longBeep(600);
    shortBeep(600);
    longBeep(800);
}

void setup()
{
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
}

void loop()
{
    happyBirthday();

    delay(2000);
}
