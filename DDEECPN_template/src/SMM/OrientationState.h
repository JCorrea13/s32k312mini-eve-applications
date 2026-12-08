/*
 * OrientationState.h
 * This file contains functions to enable and subscribe to Orientation changes.
 */

#ifndef SMM_ORIENTATIONSTATE_H_
#define SMM_ORIENTATIONSTATE_H_

typedef void (orientationCallbackFunction)(uint8_t side);

/**
 * This function enables the orientation monitoring.
 */
void enableOrientationMonitoring(void);

/**
 * This function sets a callback for when there is a orientation change event.
 *
 * @param callback the function to be called when there is a orientation change.
 * The callback function should accept a uint8_t parameter that will contain an integer value
 * from 1 to 6 representing the side of the cube that is face up.
 */
void setCallbackForOrientationChange(orientationCallbackFunction callback);

#endif /* SMM_ORIENTATIONSTATE_H_ */
