#include "include/Led.h"

// use this to select the number of leds that we have on the satellite 
uint8_t NeoPixel_Pin = 13;
uint8_t num_leds = 4;

Adafruit_NeoPixel NeoPixel(num_leds, NeoPixel_Pin, NEO_GRB + NEO_KHZ800);

// LED colors
uint32_t White = NeoPixel.Color(255, 255, 255); //white color
uint32_t Blue  = NeoPixel.Color(25, 45, 95); // navy blue color
uint32_t Gold  = NeoPixel.Color(245, 170, 25); // gold color

void led_setup( void ){
    NeoPixel.begin();
    NeoPixel.setBrightness(255);
    NeoPixel.clear();
    NeoPixel.show();
}

int led_Safe(int debug){
    if (debug == 1) Serial.println("In Safe mode");

    for (int i = 0; i < NumPixels; i++) {
        NeoPixel.clear();
        NeoPixel.setPixelColor(i, White);
        NeoPixel.show();
        delay(500);
    }
    NeoPixel.clear();
    NeoPixel.show();
    return 6;
}

int led_Standby(int debug){
    if (debug == 1) Serial.println("In StandBy mode");

    NeoPixel.fill(Blue, 0, NumPixels);
    NeoPixel.show();

    delay(3000);
    NeoPixel.clear();
    NeoPixel.show();

    return 7;
}

int led_Science(int debug){
    // place the led order for Science mode
    if (debug == 1) Serial.println("In Science mode");
    NeoPixel.setBrightness(255);
    NeoPixel.fill(Gold, 0, NumPixels);
    NeoPixel.show();

    delay(3000);

    // Dim LEDs
    NeoPixel.setBrightness(80);
    NeoPixel.show();

    delay(3000);

    // Restore brightness
    NeoPixel.setBrightness(255);
    NeoPixel.clear();
    NeoPixel.show();

    return 8;
}

int set_mode(uint8_t mode){
    int debug = 1;
    switch(mode){
        case ARG_SAFE:
            // run safe led order 
            return led_Safe(debug);
        case ARG_STANDBY: 
            // run standby led order 
            return led_Standby(debug);       
        case ARG_SCIENCE: 
            // run Science led order
            return led_Science(debug);
        defult: return -1;

    }    
}
