#include <Adafruit_NeoPixel.h>

#define PIN        5
#define NUM_LEDS   100
#define NUM_LEDS_UNBURNT 77
#define BRIGHTNESS 50

#define MAX_HUE    65536
#define CYCLE_MS   5000

Adafruit_NeoPixel strip(NUM_LEDS, PIN, NEO_RGB + NEO_KHZ800);

String inputBuffer = "";
int x = 170;
int dir = 1;

const int N = 100;
int order[N];
int sats[N];

void setup() {
  Serial.begin(9600);
  strip.begin();
  strip.setBrightness(BRIGHTNESS);

  randomSeed(analogRead(A0));

  for (int i = 0; i < N; i++) {
    order[i] = i;
  }

    shuffleArray(order, N);
    init_sats(sats, N);

    for (int i=0; i<N; i++) {
      Serial.println(sats[i]);
    }
}

void loop() {
  
  // int j = 0;
  // while (j < MAX_HUE) {
  //   for (int i=0; i<NUM_LEDS; i++) {
  //     strip.setPixelColor(i, strip.ColorHSV((i % 16) * MAX_HUE/16 + j, 255, 255));
  //   }
  //   strip.show();
  //   delay(CYCLE_MS/100);
  //   j += MAX_HUE / 100;
  // } 
  //snake();
  //fade();
  //fade();
  //candy_cane();
}

void fade() {
  int j = 0;
  while (j < MAX_HUE) {
    for (int i=0; i<NUM_LEDS_UNBURNT; i++) {
      strip.setPixelColor(i, strip.ColorHSV(j, 255, 255));
    }
    strip.show();
    delay(CYCLE_MS/100);
    j += MAX_HUE / 100;
  } 
}

void snake() {
  int snake_len = 40;
  for (int i=0; i<NUM_LEDS_UNBURNT-snake_len; i++) {
    strip.clear();
    for (int j=i; j<snake_len+i; j++){
      strip.setPixelColor(order[j], strip.ColorHSV(MAX_HUE/snake_len*(j-i), 255, 255));
    }
    strip.show();
    delay(50);
  }

  for (int i=NUM_LEDS_UNBURNT-snake_len-1; i>=0; i--) {
    strip.clear();
    for (int j=i; j<snake_len+i; j++){
      strip.setPixelColor(order[j], strip.ColorHSV(MAX_HUE/snake_len*(j-i), 255, 255));
    }
    strip.show();
    delay(50);
  }
}

void candy_cane() {
  int snake_len = 40;
  for (int i=0; i<NUM_LEDS; i++) {
    strip.clear();
    for (int j=0; j<NUM_LEDS; j++){
      int idx = (i + j) % NUM_LEDS;
      strip.setPixelColor(order[idx], strip.ColorHSV(0, sats[j], 255));
      
    }
    strip.show();
    delay(20);
  }
}

void shuffleArray(int *array, int size) {
  for (int i = size - 1; i > 0; i--) {
    int j = random(i + 1); // random number from 0 to i
    int temp = array[i];
    array[i] = array[j];
    array[j] = temp;
  }
}

void init_sats(int *array, int size) {
  int k = 2;
  for (int i=0; i<size/2; i++) {
    array[i] = (max(min(k*i-size/4, size/2), 0)*2.0)/size*80+175;
  }

  for (int i=size/2; i<size; i++) {
    array[i] = 255 - ((max(min(k*(i-size/2)-size/4, size/2), 0)*2.0)/size*80+175) + 175;
  }
}



