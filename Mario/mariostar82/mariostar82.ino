#include <Adafruit_NeoPixel.h>

#define BUTTON_PIN   4    
#define PIXEL_PIN    6    
#define PIXEL_COUNT 82
Adafruit_NeoPixel strip = Adafruit_NeoPixel(PIXEL_COUNT, PIXEL_PIN, NEO_GRB + NEO_KHZ800);

bool oldState = HIGH;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  strip.begin();
  yellowIdle();
  strip.show(); // Initialize all pixels to 'off'
}

void loop() {

  // Get current button state.
  bool newState = digitalRead(BUTTON_PIN);

  // Check if state changed from high to low (button press).
  if (newState == LOW && oldState == HIGH) {
    // Short delay to debounce button.
    delay(20);
    // Check if button is still low after debounce.
    newState = digitalRead(BUTTON_PIN);
    if (newState == LOW) {
      starkenWipe(50);
    }
  }
  oldState = newState;

}

// yyyaaaaaaaah
void starkenWipe(uint8_t wait) {
  for(uint16_t i=0; i<15; i++) {
    colorWipe(strip.Color(255, 0, 0), 1);
    delay(wait);  
    colorWipe(strip.Color(0, 255, 0), 1);  
    delay(wait);
    colorWipe(strip.Color(0, 0, 255), 1);  
    delay(wait);
    colorWipe(strip.Color(255, 255, 0), 1);  
    delay(wait);
    colorWipe(strip.Color(0, 255, 255), 1);  
    delay(wait);
    colorWipe(strip.Color(127, 255, 0), 1);  
    delay(wait);
    colorWipe(strip.Color(0, 127, 127), 1);  
    delay(wait);
    colorWipe(strip.Color(127, 127, 0), 1);  
    delay(wait);
    colorWipe(strip.Color(0, 255, 127), 1);  
    delay(wait);
    colorWipe(strip.Color(255, 255, 0), 1);  
    delay(wait);
  }
}


// Set all to yellow 
void yellowIdle() {
  for(uint16_t i=0; i<strip.numPixels(); i++) {
    strip.setPixelColor(i, strip.Color(255, 255, 0));
  }
  strip.show();

}

// Fill the dots one after the other with a color
void colorWipe(uint32_t c, uint8_t wait) {
  for(uint16_t i=0; i<strip.numPixels(); i++) {
    strip.setPixelColor(i, c);
    strip.show();
    delay(wait);
  }
}
