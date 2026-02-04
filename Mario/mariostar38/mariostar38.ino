#include <Adafruit_NeoPixel.h>

  e button getting checked every cycle
Adafruit_NeoPixel strip = Adafruit_NeoPixel(PIXEL_COUNT, PIXEL_PIN, NEO_GRB + NEO_KHZ800);


void setup() {
  Serial.begin(9600);
  Serial.println("ready");
  strip.begin();
  yellowIdle();
  strip.show(); // Initialize all pixels to 'off'
}

void loop() {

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

void getButton()
{
 if( buttonLastChecked == 0 ) // see if this is the first time checking the buttons
   buttonLastChecked = millis()+BUTTONDELAY;  // force a check this cycle
 if( millis() - buttonLastChecked > BUTTONDELAY ) { // make sure a reasonable delay passed
   if( int buttNum = buttonPushed(buttonPin) ) {
     Serial.print("Button "); Serial.print(buttNum); Serial.println(" was pushed.");  
   }
   buttonLastChecked = millis(); // reset the lastChecked value
 }
 return buttNum
}


int buttonPushed(int pinNum) {
 int val = 0;         // variable to store the read value
   val = analogRead(pinNum);   // read the input pin
   
   #ifdef DEBUG_ON
     if ( val >= 10) {
     Serial.println(val);
     }
   #endif

  if ( val >= (1023-ERROR_WINDOW) ) { // switch 1 = 1023
     #ifdef DEBUG_ON
     Serial.println("switch 1 pressed/triggered");
     #endif
     return 1;
   }
   else if ( val >= (960-ERROR_WINDOW) and val <= (960+ERROR_WINDOW) ) { // switch 2 = 960
     #ifdef DEBUG_ON
     Serial.println("switch 2 pressed/triggered");
     #endif
     return 2;
   }
   else if ( val >= (880-ERROR_WINDOW) and val <= (880+ERROR_WINDOW) ) { // switch 3 = 880
     #ifdef DEBUG_ON
     Serial.println("switch 3 pressed/triggered");
     #endif
     return 3;
   }

   else if ( val >= (810-ERROR_WINDOW) and val <= (810+ERROR_WINDOW) ) { // switch 4 = 810
     #ifdef DEBUG_ON
     Serial.println("switch 4 pressed/triggered");
     #endif
     return 4;
   }
   else if ( val >= (750-ERROR_WINDOW) and val <= (750+ERROR_WINDOW) ) { // switch 5 = 750
     #ifdef DEBUG_ON
     Serial.println("switch 5 pressed/triggered");
     #endif
     return 5;
   }
   else if ( val >= (700-ERROR_WINDOW) and val <= (700+ERROR_WINDOW) ) { // switch 6 = 700
     #ifdef DEBUG_ON
     Serial.println("switch 6 pressed/triggered");
     #endif
     return 6;
   }
   else if ( val >= (660-ERROR_WINDOW) and val <= (660+ERROR_WINDOW) ) { // switch 7 = 660
     #ifdef DEBUG_ON
     Serial.println("switch 7 pressed/triggered");
     #endif
     return 7;
   }
   else if ( val >= (620-ERROR_WINDOW) and val <= (620+ERROR_WINDOW) ) { // switch 8 = 620
     #ifdef DEBUG_ON
     Serial.println("switch 8 pressed/triggered");
     #endif
     return 8;
   }
   else if ( val >= (580-ERROR_WINDOW) and val <= (580+ERROR_WINDOW) ) { // switch 9 = 580
     #ifdef DEBUG_ON
     Serial.println("switch 9 pressed/triggered");
     #endif
     return 9;
   }
   else if ( val >= (550-ERROR_WINDOW) and val <= (555+ERROR_WINDOW) ) { // switch 10 = 555
     #ifdef DEBUG_ON
     Serial.println("switch 10 pressed/triggered");
     #endif
     return 10;
   }
   else if ( val >= (500-ERROR_WINDOW) and val <= (500+ERROR_WINDOW) ) { // switch 11 = 500
     #ifdef DEBUG_ON
     Serial.println("switch 11 pressed/triggered");
     #endif
     return 11;
   }
   else if ( val >= (525-ERROR_WINDOW) and val <= (525+ERROR_WINDOW) ) { // switch 12 = 525 (reads 0 on the board)
     #ifdef DEBUG_ON
     Serial.println("switch 12 pressed/triggered");
     #endif
     return 12;
   }
   else
     return 0;  // no button found to have been pushed
}



