#ifndef LED_H
#define LED_H
#include "include/Types.h"
#include <Adafruit_NeoPixel.h>
#include "string.h"

extern uint8_t NeoPixel_Pin;
extern uint8_t num_leds; 

extern Adafruit_NeoPixel NeoPixel;

extern uint32_t white;
extern uint32_t Blue;
extern uint32_t Gold;

void led_setup( void );

int led_Safe(int debug);

int led_Standby(int debug);

int led_Science(int debug);

int set_mode(uint8_t mode);

#endif