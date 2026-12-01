#include <Adafruit_NeoPixel.h>

#define LED_PIN 2      // D6 sur Nano 3 miniEVB
#define NUM_LEDS 18     // change : 8, 16, 30...

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin();
  strip.setBrightness(80);
  strip.show(); // éteint tout au démarrage
}

void loop() {
  // Effet Vintage 80s : orange -> rose -> violet
  vintage80s();
}

void vintage80s() {
  for (long hue = 0; hue < 65536; hue += 256) {
    for (int i = 0; i < strip.numPixels(); i++) {
      int pixelHue = hue + (i * 65536L / strip.numPixels());
      // On reste dans les tons chauds 80s
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue % 12000)));
    }
    strip.show();
    delay(20);
  }
}
