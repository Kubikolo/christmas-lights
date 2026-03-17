#include <Adafruit_NeoPixel.h>
#include <IRremote.h>

const int RECV_PIN = 2; // IR receiver output pin

#define PIN        6
#define NUM_LEDS   100
#define BRIGHTNESS 50

#define MAX_HUE    65536

Adafruit_NeoPixel strip(NUM_LEDS, PIN, NEO_RGB + NEO_KHZ800);

int order[NUM_LEDS];
int sats[NUM_LEDS];

int cycle_ms = 5000;
long frame;
long offset = 0;
bool selecting = false;

void setup() {
  Serial.begin(9600);
  strip.begin();
  strip.setBrightness(BRIGHTNESS);

  randomSeed(analogRead(A0));

  for (int i = 0; i < NUM_LEDS; i++) {
    order[i] = i;
  }

  shuffleArray(order, NUM_LEDS);
  init_sats(sats, NUM_LEDS);

  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK);
}

void loop() {

  // if (IrReceiver.decode()) {
  //   uint16_t command = IrReceiver.decodedIRData.command;
  //   if (command == 0x40) {
  //     if (cycle_ms >= 1000) {
  //       cycle_ms -= 500;
  //     }
  //     selecting = false;
  //   } else if (command == 0x44) {
  //     if (cycle_ms <= 9500) {
  //       cycle_ms += 500;
  //     }
  //     selecting = false;
  //   } else {
  //     IrReceiver.printIRResultShort(&Serial);
  //     Serial.println();
  //     selecting = true;
  //   }

  //   if (!selecting) {
  //     offset = (((1000*millis())/cycle_ms) % 1000) - frame;
  //   }
  //   Serial.println(cycle_ms);

  //   IrReceiver.resume();
  // }
  // if (!selecting) {
  //   frame = (((1000*millis())/cycle_ms) - offset) % 1000;
  //   candy_cane(frame);
  // }
  frame = (((1000*millis())/cycle_ms) - offset) % 1000;
  candy_cane(frame);
  delay(20);
}

void fade(int j) {
  int hue = (j * MAX_HUE) / 1000;
  for (int i=0; i<NUM_LEDS; i++) {
    strip.setPixelColor(i, strip.ColorHSV(hue, 255, 255));
  }
  strip.show();
}

void snake(int k) {
  int snake_len = 50;

  if (k >= 500) {
    int i = (k * (NUM_LEDS-snake_len)) / 500;
    strip.clear();
    for (int j=i; j<snake_len+i; j++){
      strip.setPixelColor(order[j], strip.ColorHSV(MAX_HUE/snake_len*(j-i), 255, 255));
    }
    strip.show();
  } else {
    int i = ((1000-k) * (NUM_LEDS-snake_len)) / 500;
    strip.clear();
    for (int j=i; j<snake_len+i; j++){
      strip.setPixelColor(order[j], strip.ColorHSV(MAX_HUE/snake_len*(j-i), 255, 255));
    }
    strip.show();
  }
}

void candy_cane(int k) {
  int i = (k*NUM_LEDS)/1000;
  strip.clear();
  for (int j=0; j<NUM_LEDS; j++){
    int idx = (i + j) % NUM_LEDS;
    strip.setPixelColor(order[idx], strip.ColorHSV(0, sats[j], 255));

  }
  strip.show();
}

void shuffleArray(int *array, int size) {
  for (int i = size - 1; i > 0; i--) {
    int j = random(i + 1);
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



