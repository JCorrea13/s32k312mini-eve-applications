/*
 * IMU.h
 * This file contains functions to work with a IMU.
 */

#ifndef DRIVERS_IMU_H_
#define DRIVERS_IMU_H_

typedef void (orientationChangeCallbackFunction)(void);

/**
 * This function initializes the IMU.
 */
void initIMU(void);

/**
 * This function registers a callback function for when there is an orientation change.
 */
void setCallbackForOrientationChange(orientationChangeCallbackFunction callback);

#endif /* DRIVERS_IMU_H_ */
