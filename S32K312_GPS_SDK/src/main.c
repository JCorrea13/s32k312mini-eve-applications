#include "Mcal.h"
#include "Clock_Ip.h"
#include "Siul2_Port_Ip.h"
#include "IntCtrl_Ip.h"
#include "Lpuart_Uart_Ip.h"
#include <string.h>
#include "Libraries/gps/gps_parser.h"


/* Select LPUART instance (6 for S32K312MINI-EVB USB-UART, or 0) */
#define UART_INSTANCE       (6U)
#define RX_BUFFER_SIZE      (256U)

/* Buffers for TX and RX */
static const uint8_t txMessage[] = "$GPRMC,191410.10,A,4735.56340,N,00739.35380,E,12.5,145.5,181126,0.4,W,A*19";
static uint8_t rxBuffer[RX_BUFFER_SIZE];
static volatile boolean rxCompleteFlag = FALSE;

/* Helper to enable internal loopback after RTD initialization */
static void Lpuart_EnableInternalLoopback(LPUART_Type *base)
{
    base->CTRL &= ~(LPUART_CTRL_TE_MASK | LPUART_CTRL_RE_MASK);
    base->CTRL |= LPUART_CTRL_LOOPS_MASK;
    base->CTRL &= ~LPUART_CTRL_RSRC_MASK;
    base->CTRL |= (LPUART_CTRL_TE_MASK | LPUART_CTRL_RE_MASK);
}

/* Callback invoked automatically by LPUART_UART_IP_6_IRQHandler */
void Lpuart_Callback(const uint8 HwInstance, const Lpuart_Uart_Ip_EventType Event, const void *UserData)
{
    (void)UserData;

    if ((HwInstance == UART_INSTANCE) && (Event == LPUART_UART_IP_EVENT_RX_FULL))
    {
        rxCompleteFlag = TRUE;

        /* Re-arm the RX interrupt for the next incoming message */
        Lpuart_Uart_Ip_AsyncReceive(UART_INSTANCE, rxBuffer, strlen((const char *)txMessage));
    }
}

char readGPSBuffer(void)
{
	static uint8_t buffHead = 0;
	unsigned char c = rxBuffer[buffHead++];

	return c;
}

int main(void)
{
    uint32_t msgLen = strlen((const char *)txMessage);

    /* 1. Initialize Clocks, Pins, and Interrupt Controller from ConfigTools */
    Clock_Ip_Init(&Clock_Ip_aClockConfig[0]);
    Siul2_Port_Ip_Init(NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals,
                       g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);
    IntCtrl_Ip_Init(&IntCtrlConfig_0);

    /* 2. Initialize LPUART6 driver */
    Lpuart_Uart_Ip_Init(UART_INSTANCE, &Lpuart_Uart_Ip_xHwConfigPB_6);

    /* 3. Enable internal loopback mode on LPUART6 */
    Lpuart_EnableInternalLoopback(IP_LPUART_6);

    /* 4. Arm the non-blocking RX interrupt BEFORE transmitting */
    Lpuart_Uart_Ip_AsyncReceive(UART_INSTANCE, rxBuffer, msgLen);

    // CONFIGURE PTB21 as GPIO OUTPUT
    IP_SIUL2->MSCR[53] = SIUL2_MSCR_OBE(1)| SIUL2_MSCR_SSS(0);

    /* 5. Transmit the message (non-blocking interrupt transfer) */
    Lpuart_Uart_Ip_AsyncSend(UART_INSTANCE, txMessage, msgLen);

    // PIN ON
    IP_SIUL2->GPDO53 = 1U;

    // Wait for sentence to be written
    while(FALSE == rxCompleteFlag){}

    // Parse sentence
    volatile GPS_Result gps_result = parseGPS(readGPSBuffer, GPRMC);

    // PIN OFF
	IP_SIUL2->GPDO53 = 0U;

    while (1)
    {}

    return 0;
}
