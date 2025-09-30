#include <Arduino.h>
#define MA_BROCHE_ANGLE 32
#include <FastLED.h>
#include <MicroOscSlip.h>
CRGB monPixel;
MicroOscSlip<128> monOsc(&Serial);

void setup() {
  Serial.begin(115200);
  FastLED.addLeds<WS2812,27,GRB>( & monPixel, 1 );
}

void loop() {
  int maLectureAnalogique;
  maLectureAnalogique = analogRead(MA_BROCHE_ANGLE);
  monOsc.sendInt("/angle",maLectureAnalogique);


  if( maLectureAnalogique < 1365){
    monPixel = CRGB(255,0,0);
  } else if (  maLectureAnalogique < 2730){
    monPixel = CRGB(0,255,0);
  } else{
    monPixel = CRGB(0,0,255);
  }
  FastLED.show();
}
