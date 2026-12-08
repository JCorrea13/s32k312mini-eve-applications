/*
 * Screen.h
 * This file contains functions to work with a Screen.
 */

#ifndef DRIVERS_SCREEN_H_
#define DRIVERS_SCREEN_H_

/**
 * This function initializes the Screen module.
 */
void initScreen(void);

/**
 * This function sets an image to the screen.
 *
 * @param *image a pointer to the image that will be set to the screen.
 * @param size the size of the image to be set.
 */
void setImage(const uint8_t *image, const uint8_t size);

#endif /* DRIVERS_SCREEN_H_ */
