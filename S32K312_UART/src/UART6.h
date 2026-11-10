/*
 * UART.h
 *
 *  Created on: Jul 28, 2026
 *      Author: marti
 */

#ifndef UART6_H_
#define UART6_H_

void UART6_Init(void);
void UART6_SendChar(char c);
void UART6_SendString(const char *s);
char UART6_GetChar(void);

#endif /* UART6_H_ */
