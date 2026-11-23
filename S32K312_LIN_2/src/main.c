#include "Clock_Ip.h"
#include "Siul2_Port_Ip.h"
#include "Lpuart_Uart_Ip.h"
#include <string.h>
#include "Clock_Ip.h"
#include "Siul2_Port_Ip.h"
#include "Lpuart_Lin_Ip.h"
#include "IntCtrl_Ip.h"

// LIN MASTER
#define LIN_HW_INSTANCE    5U
#define LIN_FRAME_ID       0x50U
#define LIN_DATA_LEN       2U

// SERIAL PORT
#define UART_INSTANCE      6U
#define UART_TIMEOUT_US    100000U

void initSerialPort(void)
{
	/* 2. Initialize pin multiplexing (PTA15 RX, PTA16 TX) */
	Siul2_Port_Ip_Init(NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals, g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);

	/* 3. Initialize LPUART6 peripheral */
	Lpuart_Uart_Ip_Init(UART_INSTANCE, &Lpuart_Uart_Ip_xHwConfigPB_6);
}

void initLin2(void)
{
	// Siul2_Port_Ip_Init(NUM_OF_CONFIGURED_PINS, g_pin_mux_InitConfigArr);
	Lpuart_Lin_Ip_Init(LIN_HW_INSTANCE, &Lpuart_Lin_Ip_Sa_pxHwConfigPB_0);

	// NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals
	// g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals

	// LIN_HW_INSTANCE
	// Lpuart_Lin_Ip_Sa_pxHwConfigPB_0
}

void Lpuart5_Lin_Isr(void)
{
    Lpuart_Lin_Ip_IRQHandler(5U);
}

int main(void)
{
    // 1. Initialization
    Clock_Ip_Init(&Clock_Ip_aClockConfig[0]); 	// Initialize system and peripheral clocks
    initSerialPort();							// Initialize Serial Port
    IntCtrl_Ip_Init(&IntCtrlConfig_0);			// Initialize Interruption for LPUART5 for LIN 2
    initLin2();									// Initialize LIN 2



    // 2. Initialize LIN configuration
    uint8 txData[LIN_DATA_LEN] = { 0x11U, 0x22U };
	Lpuart_Lin_Ip_PduType pdu = {
		.Pid       = LIN_FRAME_ID,
		.Cs        = LPUART_LIN_IP_ENHANCED_CS,
		.Drc       = LPUART_LIN_IP_MASTER,
		.SduPtr    = txData,
		.Dl        = LIN_DATA_LEN
	};

    // 3. Transmit start msg
	const char *msg = "Application Starting!!\r\n";
    (void)Lpuart_Uart_Ip_SyncSend(
        UART_INSTANCE,
        (const uint8 *)msg,
        (uint32)strlen(msg),
        UART_TIMEOUT_US
    );

    Lpuart_Lin_Ip_StatusType result = Lpuart_Lin_Ip_SendFrame(LIN_HW_INSTANCE, &pdu);

    const char *msg2 = (result == LPUART_LIN_IP_STATUS_SUCCESS) ? "MSG Sent successfully" : "Error when sending the msg";
    (void)Lpuart_Uart_Ip_SyncSend(
		UART_INSTANCE,
		(const uint8 *)msg2,
		(uint32)strlen(msg2),
		UART_TIMEOUT_US
	);

    for (;;)
    {
        /* Idle loop */
    }
}
