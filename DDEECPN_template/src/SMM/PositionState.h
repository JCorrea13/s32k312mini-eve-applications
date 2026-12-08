/*
 * PositionState.h
 * This file contains functions to enable and subscribe to position change events.
 */

#ifndef SMM_POSITIONSTATE_H_
#define SMM_POSITIONSTATE_H_

typedef void (positionCallbackFunction)(uint32_t x, uint32_t y);

/**
 * This function enables the position monitoring.
 */
void enablePositionMonitoring(void);

/**
 * This functions sets a callback for position change events.
 *
 * @param callback the function to be called when there is a position change event.
 * The callback function should accept the following parameters:
 * 		1. x a integer value representing the coordinates in X
 * 		2. y a integer value representing the coordinates in Y
 */
void setCallbackForPositionChange(positionCallbackFunction callback);

#endif /* SMM_POSITIONSTATE_H_ */
