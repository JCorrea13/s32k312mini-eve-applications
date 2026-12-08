/*
 * @fine BLE.h
 * @brief This file exposes functions to work with the BLE module.
 */

#ifndef DRIVERS_BLE_H_

static uint8_t connected_devices[];

/**
 * This function initializes the BLE module.
 */
void bleInit(void);

/**
 * This function starts advertising the BLE service.
 */
void bleAdvStart(void);

/**
 * This function stops advertising the BLE service.
 */
void bleAdvStop(void);

/**
 * This function starts scanning for BLE services.
 */
void bleScanStart(void);

/**
 * This function stops scanning for BLE services.
 */
void bleScanStop(void);

/**
 * This functions creates a new connection.
 *
 * @param peer_addr the address of the device to connect with.
 */
void bleConnect(const uint8_t peer_addr[6]);

/**
 * This functions stops an existing connection.
 *
 * @param peer_addr the address of the device to disconnect from.
 */
void bleDisconnect(const uint8_t peer_addr[6]);

/**
 * This function reads from a connection.
 *
 * @param peer_addr the address of the device from which should be readed.
 */
void bleRead(const uint8_t peer_addr[6]);

/**
 * This function writes to a connected device.
 *
 * @param peer_addr the address of the device to write to
 * @param str the data to be written.
 * @param size the size of the data to be written.
 */
void bleWrite(const uint8_t peer_addr[6], char *str, uint8_t size);

#define DRIVERS_BLE_H_

#endif /* DRIVERS_BLE_H_ */
