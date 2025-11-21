#include <Adafruit_DotStar.h>
#define NUMPIXELS 20      // total number of LEDs in the LuMini ring RHS-LHS anticlockwise
#define DATAPIN   11
#define CLOCKPIN  13

Adafruit_DotStar strip(NUMPIXELS, DATAPIN, CLOCKPIN, DOTSTAR_BRG);

void setup() {
  strip.begin();
  strip.show();  // Initialize all pixels to 'off'
}

// ---- Function: set all LEDs to white at a given intensity ----
void setWhite(uint8_t intensity) {
  for (uint16_t i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, intensity, intensity, intensity); // R, G, B all equal = white
  }
  strip.show();
}
// --------------------------------------------------------------

void loop() {

  // ---- Colour Controls ----
  int Green = 0;    // 0–255
  int Red   = 0;    // 0–255
  int Blue  = 0;    // 0–255
  int White = 0;  // 0–255 (master intensity) (White is both a colour and a brightness control)
  // ------------------------

  // If White > 0 and colours are all zero, show pure white
  if (Red == 0 && Green == 0 && Blue == 0 && White > 0) {
    setWhite(White);
  } else {
    // Apply White as global brightness factor to colour mix
    int g = (Green * White) / 255;
    int r = (Red   * White) / 255;
    int b = (Blue  * White) / 255;

    for (uint16_t i = 0; i < strip.numPixels(); i++) {
      strip.setPixelColor(i, g, r, b);
    }
    strip.show();
  }

  delay(50);
}
