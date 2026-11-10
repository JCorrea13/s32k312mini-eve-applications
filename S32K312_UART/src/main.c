#include "UART6.h"
#include "S32K312.h"

int main(void) {

	/* UART6
	 *
	 *
	 */
    UART6_Init();

    UART6_SendString("UART OK\r\n");

    while(1)
    {
        // char c = UART6_GetChar();
        // UART6_SendChar(c+1);
    }
    return 0;
}
