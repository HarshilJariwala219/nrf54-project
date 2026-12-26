
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>


LiquidCrystal_I2C lcd(0x27, 16, 2);

int lightValue = 0;
int previousLightValue = -1;

void setup()
{
    Serial.begin(115200);

    // Configure light sensor
    pinMode(LIGHT_SENSOR_PIN, INPUT);

    // Initialize I2C LCD
    Wire.setPins(LCD_SDA, LCD_SCL);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    // Startup message
    lcd.setCursor(0, 0);
    lcd.print("PROJECT 69");
    lcd.setCursor(0, 1);
    lcd.print("LIGHT LOGGER");

    Serial.println("PROJECT 69");
    Serial.println("LIGHT LOGGER STARTED");

    delay(2000);
    lcd.clear();
}

void loop()
{
    // Read light intensity
    lightValue = analogRead(LIGHT_SENSOR_PIN);

    // Display light reading
    lcd.setCursor(0, 0);
    lcd.print("LIGHT: ");
    lcd.print(lightValue);
    lcd.print("    ");

    // Display light condition
    lcd.setCursor(0, 1);

    if (lightValue < 400)
    {
        lcd.print("BRIGHT LIGHT    ");
    }
    else
    {
        lcd.print("LOW LIGHT       ");
    }

    // Log readings on Serial Monitor
    Serial.print("Light Reading: ");
    Serial.print(lightValue);

    if (lightValue < 400)
    {
        Serial.println(" | BRIGHT LIGHT");
    }
    else
    {
        Serial.println(" | LOW LIGHT");
    }

    // Detect changes in light readings
    if (previousLightValue == -1 ||
        abs(lightValue - previousLightValue) >= 20)
    {
        Serial.println("LIGHT LEVEL CHANGED!");

        previousLightValue = lightValue;
    }

    delay(1000);
}
