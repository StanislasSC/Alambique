#include <Adafruit_NeoPixel.h>

// Define the pin and number of LEDs
#define TOTO 6
#define NUMPIXELS 730

// Create NeoPixel object
Adafruit_NeoPixel pixels(NUMPIXELS, TOTO, NEO_GRB + NEO_KHZ800);

void setup() {
    pixels.begin();
    pixels.setBrightness(100);
}

void loop() {
    // Example: Rainbow effect
    rainbow(80);
}

void rainbow(int wait) {
    for (long firstPixelHue = 0; firstPixelHue < 5 * 65536; firstPixelHue += 256) {
        for (int i = 0; i < pixels.numPixels(); i++) {
            int pixelHue = firstPixelHue + (i * 65536L / pixels.numPixels());
            pixels.setPixelColor(i, pixels.gamma32(pixels.ColorHSV(pixelHue)));
        }
        pixels.show();
        delay(wait);
    }
}

void colorWipe(uint32_t color, int wait) {
    for (int i = 0; i < pixels.numPixels(); i++) {
        pixels.setPixelColor(i, color);
        pixels.show();
        delay(wait);
    }
}