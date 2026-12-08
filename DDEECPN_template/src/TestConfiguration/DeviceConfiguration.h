/*
 * DeviceConfiguration.h
 * This file contains functions to configure the device.
 */

#ifndef TESTCONFIGURATION_DEVICECONFIGURATION_H_
#define TESTCONFIGURATION_DEVICECONFIGURATION_H_

/**
 * This function initializes the device as master.
 */
void initMasterDevice(void);

/**
 * This function initializes the devices as slave.
 */
void initSlaveDevice(void);

/**
 * This function sets the test to be executed.
 *
 * @param testId an integer value representing the identifier of the test to execute.
 * 		1. CORSI
 * 		2. WASI BD
 */
void setNeuroTest(uint8_t testId);

/**
 * This function starts the execution of the configured test.
 */
void executeTest();

#endif /* TESTCONFIGURATION_DEVICECONFIGURATION_H_ */
