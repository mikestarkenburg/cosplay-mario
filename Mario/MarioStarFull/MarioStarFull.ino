#include <SoftwareSerial.h>
#include "Adafruit_Soundboard.h"
#include <Adafruit_NeoPixel.h>

// Setup Variables
#define DEBUG_ON  // debug
#define ERROR_WINDOW 30  // buttons +/- this value
#define BUTTONDELAY 120  // buttons debounce timing
#define BUTTONPIN 0   // buttons on analog pin 0
#define SFX_TX 5 // soundboard sw serial tx
#define SFX_RX 6 // soundboard sw serial rx
#define SFX_RST 4 // soundboard reset pin
#define SFX_WAIT 50 // post command sfx delay 
#define PIXEL_PIN    8
#define PIXEL_COUNT 82

long buttonLastChecked = 0; // variable to limit the button getting checked every cycle

SoftwareSerial ss = SoftwareSerial(SFX_TX, SFX_RX);
Adafruit_Soundboard sfx = Adafruit_Soundboard(&ss, NULL, SFX_RST);
Adafruit_NeoPixel strip = Adafruit_NeoPixel(PIXEL_COUNT, PIXEL_PIN, NEO_GRB + NEO_KHZ800);

void setup()
{

  // Setup Serial Monitor 
  Serial.begin(9600);
  Serial.println("Here we go!");

  // Setup SoundBoard
  ss.begin(9600);
  if (!sfx.reset()) {
    Serial.println("SFX not found...");
    while (1);
  }
  Serial.println("SFX ready...");

  //Setup Neopixels
  strip.begin();
  yellowIdle();
  Serial.println("NEO pixels ready...");
  Serial.println("OK, Push a button!");
  
  
}

void loop()
{
 // Check the Buttons (with debounce)
 if( buttonLastChecked == 0 ) // see if this is the first time checking the buttons
   buttonLastChecked = millis()+BUTTONDELAY;  // force a check this cycle
 if( millis() - buttonLastChecked > BUTTONDELAY ) { // make sure a reasonable delay passed
   if( int buttNum = buttonPushed(BUTTONPIN) ) {
   Serial.print("Button "); Serial.print(buttNum); Serial.println(" was pushed.");  
      
// take action on the button press!

   switch (buttNum) {
          case 1:
            Serial.println("executing Yellow Idle");
            yellowIdle();
            break;
          case 2:
            Serial.println("executing starkenWipe");
            if (! sfx.playTrack("MBINVINCWAV") ) {
            Serial.println("Failed to play track?");
            }
            starkenWipe(50);
            Serial.println("stopping audio");
            if (! sfx.stop() ) Serial.println("Failed to stop");
            delay(SFX_WAIT);
            break;
          case 3:
            Serial.println("executing Red Idle");
            for(uint16_t i=0; i<strip.numPixels(); i++) {
            strip.setPixelColor(i, strip.Color(255, 0, 0));
            strip.show();
            }
            break;
          case 4:
            Serial.println("executing Orange Idle");
            for(uint16_t i=0; i<strip.numPixels(); i++) {
            strip.setPixelColor(i, strip.Color(255, 128, 0));
            strip.show();
            }
            break;
          case 5:
            Serial.println("executing Green Idle");
            for(uint16_t i=0; i<strip.numPixels(); i++) {
            strip.setPixelColor(i, strip.Color(0, 255, 0));
            strip.show();
            }
            break;
          case 6:
            Serial.println("executing Blue Idle");
            for(uint16_t i=0; i<strip.numPixels(); i++) {
            strip.setPixelColor(i, strip.Color(0, 255, 196));
            strip.show();
            }
            break;
          case 7:
            Serial.println("executing Pink Idle");
            for(uint16_t i=0; i<strip.numPixels(); i++) {
            strip.setPixelColor(i, strip.Color(255, 0, 255));
            strip.show();
            }
            break;
          case 8:
            Serial.println("executing coin sound");
            if (! sfx.playTrack("MBCOINSOOGG") ) {
            Serial.println("Failed to play track?");
            }
            break;
          case 9:  // mario dies sound
            Serial.println("executing MB Die");
            if (! sfx.playTrack("MBDIEMANOGG") ) {
            Serial.println("Failed to play track?");
            }
            delay(SFX_WAIT);
            break;
          case 10:
            Serial.println("executing theme");
            if (! sfx.playTrack("MBTHEMEOOGG") ) {
            Serial.println("Failed to play track?");
            }
            delay(SFX_WAIT);
            break;
          case 11:  // stop sound
            Serial.println("stopping audio");
            if (! sfx.stop() ) Serial.println("Failed to stop");
            delay(SFX_WAIT);
            break;
          case 12:  //mushroom
            Serial.println("executing mushroom"); // reads 0 on the board
            if (! sfx.playTrack("MBMUSHRO.OGG") ) {
            Serial.println("Failed to play track?");
            }
            delay(SFX_WAIT);
            break;
        }    
   }
   buttonLastChecked = millis(); // reset the lastChecked value
   }    
 }


int buttonPushed(int pinNum) {
 int val = 0;         // variable to store the read value
   val = analogRead(pinNum);   // read the input pin
   
   #ifdef DEBUG_ON
     if ( val >= 30+ERROR_WINDOW) {
     Serial.println(val);
     }
   #endif

  if ( val >= (1023-ERROR_WINDOW) ) { // switch 1 = 1023
     #ifdef DEBUG_ON
     Serial.println("switch 1 pressed");
     #endif
     return 1;
   }
   else if ( val >= (940-ERROR_WINDOW) and val <= (940+ERROR_WINDOW) ) { // switch 2 = 940
     #ifdef DEBUG_ON
     Serial.println("switch 2 pressed");
     #endif
     return 2;
   }
   else if ( val >= (860-ERROR_WINDOW) and val <= (860+ERROR_WINDOW) ) { // switch 3 = 860
     #ifdef DEBUG_ON
     Serial.println("switch 3 pressed/triggered");
     #endif
     return 3;
   }

   else if ( val >= (800-ERROR_WINDOW) and val <= (800+ERROR_WINDOW) ) { // switch 4 = 810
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


// yyyaaaaaaaah
void starkenWipe(uint8_t wait) {
  for(uint16_t i=0; i<5; i++) {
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
    strip.setPixelColor(i, strip.Color(255, 200, 0));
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

//Theatre-style crawling lights with rainbow effect
void theaterChaseRainbow(uint8_t wait) {
  for (int j=0; j < 256; j++) {     // cycle all 256 colors in the wheel
    for (int q=0; q < 3; q++) {
      for (uint16_t i=0; i < strip.numPixels(); i=i+3) {
        strip.setPixelColor(i+q, Wheel( (i+j) % 255));    //turn every third pixel on
      }
      strip.show();

      delay(wait);

      for (uint16_t i=0; i < strip.numPixels(); i=i+3) {
        strip.setPixelColor(i+q, 0);        //turn every third pixel off
      }
    }
  }
}

// Input a value 0 to 255 to get a color value.
// The colours are a transition r - g - b - back to r.
uint32_t Wheel(byte WheelPos) {
  WheelPos = 255 - WheelPos;
  if(WheelPos < 85) {
    return strip.Color(255 - WheelPos * 3, 0, WheelPos * 3);
  }
  if(WheelPos < 170) {
    WheelPos -= 85;
    return strip.Color(0, WheelPos * 3, 255 - WheelPos * 3);
  }
  WheelPos -= 170;
  return strip.Color(WheelPos * 3, 255 - WheelPos * 3, 0);
}
