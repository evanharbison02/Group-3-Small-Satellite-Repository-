#ifndef LED_H
#define LED_H

/**
 * @file Led.h
 * @brief NeoPixel LED control interface for satellite mode indication.
 *
 * Declares the NeoPixel hardware configuration, the shared color
 * constants, and the functions that play each operating mode's LED
 * pattern (Safe, Standby, Science).
 */

#include "include/Types.h"
#include <Adafruit_NeoPixel.h>
#include "string.h"

/**
 * @brief GPIO pin the NeoPixel data line is connected to.
 *
 * Defined in the .cpp (currently pin 13).
 */
extern uint8_t NeoPixel_Pin;

/**
 * @brief Number of LEDs on the NeoPixel strip.
 *
 * Defined in the .cpp (currently 4). Change it there to match the
 * number of LEDs on the satellite.
 */
extern uint8_t num_leds;

/**
 * @brief Global NeoPixel driver instance.
 *
 * Constructed from NeoPixel_Pin and num_leds using the NEO_GRB + NEO_KHZ800
 * pixel format. led_setup() must be called before it is used.
 */
extern Adafruit_NeoPixel NeoPixel;

/** @brief Packed 32-bit color for white (255, 255, 255). */
extern uint32_t White;

/** @brief Packed 32-bit color for navy blue (25, 45, 95). */
extern uint32_t Blue;

/** @brief Packed 32-bit color for gold (245, 170, 25). */
extern uint32_t Gold;

/**
 * @brief Initializes the NeoPixel strip.
 *
 * Starts the driver, sets brightness to maximum (255), clears all pixels,
 * and pushes the cleared state to the strip. Call once during startup,
 * before any of the led_* mode functions.
 */
void led_setup( void );

/**
 * @brief Plays the Safe mode LED pattern.
 *
 * Lights each LED white one at a time, in order, for 500 ms each, then
 * turns all LEDs off. Blocks for roughly num_leds * 500 ms.
 *
 * @param debug Pass 1 to print a mode message over Serial; any other
 *              value suppresses output.
 * @return      6 (Safe mode status code).
 */
int led_Safe(int debug);

/**
 * @brief Plays the Standby mode LED pattern.
 *
 * Fills all LEDs with navy blue for 3 seconds, then turns them off.
 * Blocks for about 3 seconds.
 *
 * @param debug Pass 1 to print a mode message over Serial; any other
 *              value suppresses output.
 * @return      7 (Standby mode status code).
 */
int led_Standby(int debug);

/**
 * @brief Plays the Science mode LED pattern.
 *
 * Fills all LEDs with gold at full brightness for 3 seconds, dims them
 * to a brightness of 80 for another 3 seconds, then restores full
 * brightness and turns all LEDs off. Blocks for about 6 seconds.
 *
 * @param debug Pass 1 to print a mode message over Serial; any other
 *              value suppresses output.
 * @return      8 (Science mode status code).
 */
int led_Science(int debug);

/**
 * @brief Selects and runs the LED pattern for an operating mode.
 *
 * Dispatches on @p mode to led_Safe(), led_Standby(), or led_Science().
 * Debug output is always enabled for the dispatched call.
 *
 * @param mode An argument_id value: ARG_SAFE, ARG_STANDBY, or ARG_SCIENCE.
 * @return     The status code of the selected pattern (6 for Safe,
 *             7 for Standby, 8 for Science), or -1 if @p mode is not a
 *             recognized mode.
 */
int set_mode(uint8_t mode);

#endif