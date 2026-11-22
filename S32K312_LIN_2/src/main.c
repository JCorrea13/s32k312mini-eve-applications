#include "Clock_Ip.h"
#include "Siul2_Port_Ip.h"
#include "Lpuart_Uart_Ip.h"
#include <string.h>

#define UART_INSTANCE      6U
#define UART_TIMEOUT_US    100000U

int main(void)
{
    const char *msg = "Hello World!!\r\n";

    /* 1. Initialize system and peripheral clocks */
    Clock_Ip_Init(&Clock_Ip_aClockConfig[0]);

    /* 2. Initialize pin multiplexing (PTA15 RX, PTA16 TX) */
    Siul2_Port_Ip_Init(NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals, g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);

    /* 3. Initialize LPUART6 peripheral */
    Lpuart_Uart_Ip_Init(UART_INSTANCE, &Lpuart_Uart_Ip_xHwConfigPB_6);

    /* 4. Transmit "Hello World" over serial */
    (void)Lpuart_Uart_Ip_SyncSend(
        UART_INSTANCE,
        (const uint8 *)msg,
        (uint32)strlen(msg),
        UART_TIMEOUT_US
    );

    for (;;)
    {
        /* Idle loop */
    }
}
