/**
 * @file ambilight_controller.ino
 * @brief Robust & Anti-Flicker Ambilight Controller for Arduino Nano/Uno.
 * @author Hasan Emre
 * @date 2026
 * * @details This code implements a defensive programming approach against 
 * serial buffer overflows caused by high frame rates (50 FPS) on 8-bit microcontrollers.
 * It drops corrupted or delayed packets instead of displaying them, eliminating the 
 * "lightning flash" (flicker) effect common in Adalight setups.
 */

#include <FastLED.h>

#define NUM_LEDS 104
#define DATA_PIN 3
#define SERIAL_RATE 500000 

CRGB leds[NUM_LEDS];
const uint8_t prefix[] = {'A', 'd', 'a'};

void setup() {
  // WS2812B standard color ordering is GRB. FastLED handles the translation.
  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);
  
  Serial.begin(SERIAL_RATE);
  
  // Critical Timeout: Aligns with PC's serial stream timing to prevent lockups.
  Serial.setTimeout(10); 
  
  FastLED.clear();
  FastLED.show();
}

void loop() {
  // 1. HEADER SYNCHRONIZATION
  // Wait until the magic 'Ada' prefix is found in the stream.
  if (Serial.find((char*)prefix)) {
    
    // 2. METADATA READING (hi, lo, chk)
    uint8_t header[3];
    if (Serial.readBytes((char*)header, 3) == 3) {
      uint8_t hi  = header[0];
      uint8_t lo  = header[1];
      uint8_t chk = header[2];

      // 3. CHECKSUM VALIDATION (Defensive Layer)
      if (chk == (hi ^ lo ^ 0x55)) {
        
        // 4. LED DATA STREAMING
        // Fetch exactly 312 bytes (104 LEDs * 3 channels) directly into memory.
        size_t readCount = Serial.readBytes((char*)leds, NUM_LEDS * 3);
        
        // Only render if the frame data is 100% complete
        if (readCount == NUM_LEDS * 3) {
          FastLED.show();
        } else {
          // Packet incomplete: Flush corrupt buffer data
          while(Serial.available() > 0) Serial.read();
        }
      } else {
        // Checksum mismatch: Data misalignment detected, flush buffer
        while(Serial.available() > 0) Serial.read();
      }
    }
  }
}