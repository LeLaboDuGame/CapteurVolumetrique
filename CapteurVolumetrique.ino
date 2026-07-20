#include <FastLED.h>

#define LED_PIN 5
#define NUM_LEDS 20
#define PIR_PIN 4
const double MINUTE_BEFORE_INACTIVITY = (double) 1 / 60 * 3;

CRGB leds[NUM_LEDS];

unsigned long timeAtTheDetection = 0;
bool isDetected = false;
bool waitBeforeDetecttion = false;

double milis_to_min(const unsigned long t) {
  return (double)t / 1000 / 60;
}
double milis_to_sec(const unsigned long t){
  return (double)t / 1000;
}

void setup() {
  Serial.begin(9600);
  Serial.println("=== PIR Captor ===\n");
  pinMode(PIR_PIN, INPUT);
  Serial.println("Listening the PIR captor on port: " + String(PIR_PIN));
  Serial.println("Inactivity is set after " + String(MINUTE_BEFORE_INACTIVITY) + " minutes.");
  FastLED.addLeds<WS2812B, LED_PIN>(leds, NUM_LEDS);
}

void loop() {
  unsigned long ml = millis();
  if (digitalRead(PIR_PIN) == HIGH) {
    // logic when someone is detected
    if (!isDetected) {  // Called only ones when someone is detected
      isDetected = true;
      Serial.println("Movement detected !");
    }
    timeAtTheDetection = ml;
  }
  

  if (isDetected) {
    fill_solid(leds, NUM_LEDS, CRGB::Red);
    if (milis_to_min(ml - timeAtTheDetection) > MINUTE_BEFORE_INACTIVITY) {  // Check for inactivity
      isDetected = false;
      timeAtTheDetection = ml;
      Serial.println("Nobody was detected during: " + String(MINUTE_BEFORE_INACTIVITY) + "min. Reseting.");
    }
  }else{
    fill_solid(leds, NUM_LEDS, CRGB::Green);
  }
  FastLED.show();
  
}
