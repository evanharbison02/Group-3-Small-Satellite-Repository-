#ifndef ATTITUDE
#define ATTITUDE

/**
 * @file Attitude.h
 * @brief Mock attitude control interface for the reaction wheels.
 *
 * Declares the rotation direction type and the placeholder functions used
 * to simulate running and stopping the wheels on each axis. The functions
 * only print over Serial and return status values until the real hardware
 * drivers are written.
 */

#include "include/Types.h"
#include <Arduino.h>

/**
 * @brief Display names of the three spacecraft axes.
 *
 * Indexed 0 to 2 as { "X", "Y", "Z" }. Defined in the .cpp. The array size
 * is not visible from this header, so do not use sizeof() on it in other files.
 */
extern const char* axis_of_three[];

/**
 * @brief Direction of current through a wheel, and so its rotation direction.
 */
typedef enum {
    CC, /**< Counter-clockwise current direction. */
    CW, /**< Clockwise current direction. */
} direction;

/**
 * @brief Mock: runs the wheel on one axis in the given direction.
 *
 * Prints "running: <axis> <CC|CW>" over Serial. The .cpp converts @p axis
 * to an array index by subtracting 2, so it expects an argument_id axis
 * value (ARG_X, ARG_Y, ARG_Z) and assumes ARG_X == 2.
 *
 * @param axis An axis argument_id value (ARG_X, ARG_Y, or ARG_Z). Values
 *             outside this range index past the end of axis_of_three.
 * @param dir  Direction to run: CC or CW.
 * @return     The zero-based axis index (0 for X, 1 for Y, 2 for Z), a
 *             placeholder to later map to the LEDs.
 */
int run_wheel_mock(int axis, direction dir );

/**
 * @brief Mock: stops the wheel on one axis.
 *
 * Prints "stopping: <axis>" over Serial. Uses the same axis convention as
 * run_wheel_mock().
 *
 * @param axis An axis argument_id value (ARG_X, ARG_Y, or ARG_Z). Values
 *             outside this range index past the end of axis_of_three.
 * @return     3 (placeholder status code until the hardware is available).
 */
int stop_mock(int axis);

/**
 * @brief Mock: stops the wheels on all axes.
 *
 * Prints "stopping all" over Serial (without a trailing newline).
 *
 * @return 4 (placeholder status code until the hardware is available).
 */
int stop_all_mock(void);

#endif