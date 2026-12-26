
#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>


// Create sensor and LCD objects
DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo positions
#define SERVO_MIN 3606
#define SERVO_MAX 7206

void moveServo(int angle)
{
    int servoValue = map(angle, 0, 180,
                         SERVO_MIN, SERVO_MAX);

    analogWrite(SERVO_PIN, servoValue);
}

void setup()
{
    Serial.begin(115200);

    // Initialize LCD
    Wire.setPins(P1_12, P1_11);
    Wire.begin();

    lcd.init();
    lcd.backlight();

    // Initialize DHT11
    dht.begin();

    // Initialize servo
    analogWriteResolution(16);
    analogWritePinFrequency(SERVO_PIN, 50);

    Serial.println("PROJECT 72: THERMAL MAPPING SYSTEM");
    Serial.println("----------------------------------");

    lcd.setCursor(0, 0);
    lcd.print("THERMAL MAPPING");

    lcd.setCursor(0, 1);
    lcd.print("SYSTEM STARTING");

    delay(2000);
    lcd.clear();
}

void loop()
{
    // Scan from 0 to 180 degrees
    for (int angle = 0; angle <= 180; angle += 15)
    {
        moveServo(angle);

        // Allow servo to reach position
        delay(1500);

        float temperature = dht.readTemperature();
        float humidity = dht.readHumidity();

        Serial.print("Angle: ");
        Serial.print(angle);
        Serial.print(" deg | ");

        if (isnan(temperature) || isnan(humidity))
        {
            Serial.println("DHT11 READ FAILED");

            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Angle: ");
            lcd.print(angle);
            lcd.print(" deg");

            lcd.setCursor(0, 1);
            lcd.print("Sensor Error");
        }
        else
        {
            Serial.print("Temperature: ");
            Serial.print(temperature);
            Serial.print(" C | Humidity: ");
            Serial.print(humidity);
            Serial.println(" %");

            lcd.clear();

            lcd.setCursor(0, 0);
            lcd.print("Angle: ");
            lcd.print(angle);
            lcd.print(" deg");

            lcd.setCursor(0, 1);
            lcd.print("Temp: ");
            lcd.print(temperature, 1);
            lcd.print(" C");
        }
    }

    // Scan back from 180 to 0 degrees
    for (int angle = 180; angle >= 0; angle -= 15)
    {
        moveServo(angle);

        delay(1500);

        float temperature = dht.readTemperature();
        float humidity = dht.readHumidity();

        Serial.print("Angle: ");
        Serial.print(angle);
        Serial.print(" deg | ");

        if (isnan(temperature) || isnan(humidity))
        {
            Serial.println("DHT11 READ FAILED");

            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Angle: ");
            lcd.print(angle);
            lcd.print(" deg");

            lcd.setCursor(0, 1);
            lcd.print("Sensor Error");
        }
        else
        {
            Serial.print("Temperature: ");
            Serial.print(temperature);
            Serial.print(" C | Humidity: ");
            Serial.print(humidity);
            Serial.println(" %");

            lcd.clear();

            lcd.setCursor(0, 0);
            lcd.print("Angle: ");
            lcd.print(angle);
            lcd.print(" deg");

            lcd.setCursor(0, 1);
            lcd.print("Temp: ");
            lcd.print(temperature, 1);
            lcd.print(" C");
        }
    }
}
