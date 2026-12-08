/*
 * LED.h
 * This file contains functions to work with RGB LEDs.
 */

#ifndef DRIVERS_LED_H_
#define DRIVERS_LED_H_

/**
 * This function initializes the RGB LEDs.
 */
void initRGB(void);

/**
 * This function turns off the red, green and blue LEDs.
 */
void turnOffRGB(void);

/**
 * This function sets the RGB LED to a specified color.
 *
 * @param color the color that will be set to the RGB LED.
 *	color should be a valid integer in the range from 0x0 to 0xFFFFFF
 *	where:
 *		- The first 8 less significant bits represent the value for RED
 *		- The second 8 less significant bits represent the value for GREEN
 *		- The third 8 less significant bits represent the value for BLUE
 */
void setColor(uint32_t color);

/**
 * This function turns on the RGB LEDs in the using the values set by the last call
 * to the setColor function.
 */
void turnOnRGB(void);

#endif /* DRIVERS_LED_H_ */
