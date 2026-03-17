#include <Adafruit_NeoPixel.h>

#define PIN        5
#define NUM_LEDS   100
#define BRIGHTNESS 50

Adafruit_NeoPixel strip(NUM_LEDS, PIN, NEO_RGB + NEO_KHZ800);

String inputBuffer = "";

void setup() {
  Serial.begin(9600);
  strip.begin();
}

void loop() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    inputBuffer += c;

    if (inputBuffer.endsWith("\r\n")) {
      processMessage(inputBuffer);
      inputBuffer = "";
    }
  }
}

void processMessage(String msg) {
  msg.trim(); // remove whitespace including \r\n

  // Expected format: "Request: {seq}"
  const String prefix = "Request: ";
  if (msg.startsWith(prefix)) {
    String seq = msg.substring(prefix.length());
    
    int led_id = seq.toInt();
    if (led_id >= 0) {
      lightLED(led_id);
    } else {
      clearStrip();
    }
    
    // build response
    String response = "Turned on: " + seq + "\r\n";
    Serial.print(response);
  } else {
    Serial.print("Error: Invalid command\r\n");
  }
}

void lightLED(int led) {
  strip.clear();
  strip.setPixelColor(led, strip.Color(255, 255, 255));
  strip.show();
}

void clearStrip() {
  strip.clear();
  strip.show();
}
