/*
 * ExternalStorage.h
 * This file contains functions to consume resources from an external memory.
 */

#ifndef DRIVERS_EXTERNALSTORAGE_H_
#define DRIVERS_EXTERNALSTORAGE_H_

/**
 * This function initializes the external storage.
 */
void initStorage(void);

/**
 * This functions reads a resource from the external storage.
 *
 * @param *resourceName pointer to the string representing the resource name.
 * @param *buffer pointer the the buffer where the read data will be allocated.
 * @param uint32_t the size of the buffer.
 *
 * @returns a int value representing if the resource was read successfully and completed.
 * @revalue 0 if the resource was fully read and successfully written to the buffer.
 * @revalue 1 if the resource was partially read and successfully written to the buffer.
 * @revalue 2 if there was an error while reading the resource.
 */
uint8_t read(char *resourceName, uint8_t *buffer, uint32_t size);

#endif /* DRIVERS_EXTERNALSTORAGE_H_ */
