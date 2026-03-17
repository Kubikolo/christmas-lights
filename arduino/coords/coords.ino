#include <Adafruit_NeoPixel.h>

#define PIN        5
#define NUM_LEDS   77
#define BRIGHTNESS 100
#define MAX_HUE    65536

Adafruit_NeoPixel strip(NUM_LEDS, PIN, NEO_RGB + NEO_KHZ800);

int leds_theta[] = {
26,41,9,68,67,57,59,40,69,42,71,76,34,70,50,18,27,75,58,43,4,51,11,0,60,19,44,31,49,28,66,25,35,17,5,20,48,12,61,3,33,1,52,13,74,45,62,36,6,30,46,10,54,53,14,72,29,8,21,22,7,63,23,55,47,37,64,38,15,73,16,32,56,2,24,65,39
};

int leds_z[] = {
  1,0,14,71,13,38,3,2,40,37,4,15,39,45,70,19,41,34,12,10,74,33,69,36,35,72,43,64,25,73,28,16,20,47,67,57,48,44,68,5,18,11,75,21,60,42,66,50,58,46,65,54,55,49,63,31,61,7,17,6,32,51,62,76,26,22,24,52,23,30,8,29,56,9,27,59,53
};

int leds_z_rot[] = {
1,0,45,3,14,13,74,28,33,66,25,36,71,20,10,38,19,35,4,48,12,31,72,21,60,37,44,70,52,15,40,5,46,34,43,54,62,29,6,2,75,30,11,22,58,39,69,61,64,63,47,73,18,17,16,49,41,53,51,50,7,42,55,8,23,76,68,32,24,57,27,26,65,67,56,9,59
};
int i = 0;

int bright = 50;

void setup() {
  //Serial.begin(9600);
  strip.setBrightness(BRIGHTNESS);
  strip.begin();

  strip.clear();
}

void loop() {
  //test_brightness();
  theta_rainbow();
}

void test_brightness() {
  while (Serial.available()) {
    Serial.read();
    bright += 1;
    strip.setBrightness(bright);
    strip.show();
    Serial.println(bright);
  }
}

void test_white() {
  for (int i=77; i<100; i++) {
    strip.setPixelColor(i, strip.Color(255, 255, 255));
  }
  strip.show();
}

void theta_snake() {
  int snake_len = 100;
  int snake_fade = snake_len/3;
  for (int i=0; i<NUM_LEDS; i++) {
    strip.clear();
    for (int j=0; j<snake_len; j++) {
      int val;
      if (j < snake_fade) {
        val = (255*j)/snake_fade;
      } else if (j < snake_len-snake_fade) {
        val = 255;
      } else {
        val = (255*(snake_len-1-j))/snake_fade;
      }

      strip.setPixelColor(leds_theta[(i+j)%NUM_LEDS], strip.ColorHSV(i*MAX_HUE/NUM_LEDS, 0, strip.gamma8(val)));
    }
    strip.show();
    delay(100);
  }
}

void theta_rainbow() {
  for (int j=0; j<NUM_LEDS; j++){
    for (int i=0; i<NUM_LEDS; i++) {
      strip.setPixelColor(leds_theta[i], strip.ColorHSV(((i+j)%NUM_LEDS)*MAX_HUE/NUM_LEDS, 255, 255));
    }
    strip.show();
    delay(100);
  }
}

void z_rainbow() {
  for (int j=0; j<NUM_LEDS; j++){
    for (int i=0; i<NUM_LEDS; i++) {
      strip.setPixelColor(leds_z[i], strip.ColorHSV(((i+j)%NUM_LEDS)*MAX_HUE/NUM_LEDS, 255, 255));
    }
    strip.show();
    delay(10);
  }
}

void z_cane() {

  for (int i=0; i<NUM_LEDS; i++) {
    strip.clear();
    int segment = NUM_LEDS/4;
    for (int j=0; j<NUM_LEDS; j++) {
      int val;
      if (j < segment) {
        val = 0;
      } else if (j < 2*segment){
        val = (255*(j-segment)/segment);
      }else if (j < 3*segment) {
        val = 255;
      } else {
        val = (255*(NUM_LEDS-j-1))/segment;
      }

      strip.setPixelColor(leds_z_rot[(i+j)%NUM_LEDS], strip.ColorHSV(0, (val), 255));
    }
    strip.show();
    delay(10);
  }
}