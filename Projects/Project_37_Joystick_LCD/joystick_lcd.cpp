#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
    Serial.begin(115200);

    pinMode(JOY_X, INPUT);
    pinMode(JOY_Y, INPUT);
    pinMode(JOY_SW, INPUT_PULLUP);

    Wire.setPins(P1_12, P1_11);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("Joystick Ready");
    delay(1500);
    lcd.clear();
}

void loop() {
    int xValue = analogRead(JOY_X);
    int yValue = analogRead(JOY_Y);
    int buttonValue = digitalRead(JOY_SW);


    lcd.setCursor(0, 0);
    lcd.print("Direction:     ");

    lcd.setCursor(0, 1);

    // Detect joystick direction
    if (buttonValue == LOW) {
        lcd.print("BUTTON PRESSED ");
    }
    else if (xValue < 200) {
        lcd.print("LEFT            ");
    }
    else if (xValue > 800) {
        lcd.print("RIGHT           ");
    }
    else if (yValue < 200) {
        lcd.print("UP              ");
    }
    else if (yValue > 800) {
        lcd.print("DOWN            ");
    }
    else {
        lcd.print("CENTER          ");
    }



    delay(200);
}
