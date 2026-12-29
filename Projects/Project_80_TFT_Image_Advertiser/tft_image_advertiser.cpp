#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "image_data.h"

#define TFT_SCK  P1_07
#define TFT_MOSI P1_08
#define TFT_CS   P1_09
#define TFT_DC   P1_13
#define TFT_RST  P1_14

Adafruit_ST7789 tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RST);

#define DISPLAY_IMAGE_WIDTH  200
#define DISPLAY_IMAGE_HEIGHT 150

void setup()
{
    tft.init(240, 320);
    tft.setRotation(1);
    tft.invertDisplay(false);

    tft.fillScreen(ST77XX_BLACK);

    // Display resized image on the left
    for (int y = 0; y < DISPLAY_IMAGE_HEIGHT; y++)
    {
        for (int x = 0; x < DISPLAY_IMAGE_WIDTH; x++)
        {
            int sourceX = x * IMAGE_WIDTH / DISPLAY_IMAGE_WIDTH;
            int sourceY = y * IMAGE_HEIGHT / DISPLAY_IMAGE_HEIGHT;

            uint16_t pixel = image_data[sourceY * IMAGE_WIDTH + sourceX];

            tft.drawPixel(x, y + 45, pixel);
        }
    }

    // Select a pixel from the original image
    uint16_t pixel = image_data[120 * IMAGE_WIDTH + 160];

    // Extract RGB565 components
    uint8_t red   = (pixel >> 11) & 0x1F;
    uint8_t green = (pixel >> 5) & 0x3F;
    uint8_t blue  = pixel & 0x1F;

    // Convert RGB565 to RGB888
    red   = (red << 3) | (red >> 2);
    green = (green << 2) | (green >> 4);
    blue  = (blue << 3) | (blue >> 2);

    // Convert RGB values into hexadecimal
    char hexColor[8];

    sprintf(hexColor, "#%02X%02X%02X", red, green, blue);

    // Display colour information on the right
    tft.fillRect(205, 45, 115, 150, ST77XX_BLACK);

    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(2);

    tft.setCursor(205, 55);
    tft.print("RGB COLOR");

    tft.setCursor(205, 90);
    tft.print(hexColor);

    // Display individual RGB values
    tft.setTextSize(1);

    tft.setCursor(205, 130);
    tft.print("R: ");
    tft.print(red);

    tft.setCursor(205, 150);
    tft.print("G: ");
    tft.print(green);

    tft.setCursor(205, 170);
    tft.print("B: ");
    tft.print(blue);
}

void loop()
{
}