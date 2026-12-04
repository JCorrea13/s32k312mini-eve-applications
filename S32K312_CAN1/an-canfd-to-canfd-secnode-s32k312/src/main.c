#include "Mcal.h"
#include "Clock_Ip.h"
#include "FlexCAN_Ip.h"
#include "IntCtrl_Ip.h"
#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"
#include "GPIO.h"
#include "PIT_TIMER.h"

#define DEVICE_ID					(0x02)

#define RX_MB_IDX                  	(0U)
#define TX_MB_IDX                  	(1U)
#define TX_BUF_LEN					(8U)
#define FLEXCAN_NUMBER_OF_MSG      	(10U)
#define TIMEOUT_VALUE              	(1000U)
#define ENABLE_PERIODIC_MSG			(0U)

Flexcan_Ip_MsgBuffType aRxDataBuffer[FLEXCAN_NUMBER_OF_MSG];

Flexcan_Ip_DataInfoType RxInfo = {
        .msg_id_type = FLEXCAN_MSG_ID_STD,
        .data_length = 8U,
        .is_polling = FALSE,
        .is_remote = FALSE
};
Flexcan_Ip_DataInfoType TxInfo = {
        .msg_id_type = FLEXCAN_MSG_ID_STD,
        .data_length = 8U,
        .is_polling = FALSE,
        .is_remote = FALSE
};

static const uint32 idsToListen[] = {
#if DEVICE_ID == 0x01
		0x02,
		0x03,
#elif DEVICE_ID == 0x02
		0x01,
		0x04
#elif DEVICE_ID == 0x03
		0x01,
		0x02
#elif DEVICE_ID == 0x04
		0x01,
		0x03
#endif
};

void reactToIncomingMsg(uint32 buffIdx)
{

	uint8 totalIdsToListen = sizeof(idsToListen) / sizeof(idsToListen[0]);
	for(uint8 i = 0; i < totalIdsToListen; i ++)
	{
		uint8 transmitterDeviceId = aRxDataBuffer[buffIdx].data[0];
		if(idsToListen[i] == transmitterDeviceId)
		{
#if DEVICE_ID == 0x01
		turnOnGreenLed();
#elif DEVICE_ID == 0x02
		turnOnBlueLed();
#elif DEVICE_ID == 0x03
		turnOnRedLed();
#elif DEVICE_ID == 0x04
		turnOnRedLed();
		turnOnGreenLed();
		turnOnBlueLed();
#endif
			setInterruptCallbackForTimer(1000, resetRGB);
		}
	}
}

void FlexCAN_UserCallback(uint8 instance,
                          Flexcan_Ip_EventType eventType,
                          uint32 buffIdx,
                          const struct FlexCANState *driverState)

{
    if (FLEXCAN_EVENT_RX_COMPLETE == eventType)
    {
    	reactToIncomingMsg(buffIdx);

		// Configure Rx message buffers
    	uint8 totalIdsToListen = sizeof(idsToListen) / sizeof(idsToListen[0]);
		for(uint8 i = 0; i < totalIdsToListen; i ++)
		{
			FlexCAN_Ip_Receive(INST_FLEXCAN_0, i, &aRxDataBuffer[i], TRUE);
		}
    }

    (void)instance;
    (void)buffIdx;
    (void)driverState;
}

uint8 fill8Data(uint8 *data)
{
	static uint8 msgCounter = 1;

	data[0] = DEVICE_ID;	// Node's ID
	data[1] = 0x01;		 	// Button current state
	data[2] = msgCounter++;	// Current msg counter

	// Telemetry data
	data[3] = DEVICE_ID;
	data[4] = DEVICE_ID;
	data[5] = DEVICE_ID;
	data[6] = DEVICE_ID;
	data[7] = DEVICE_ID;
}

void sendCANmsg(void)
{
	uint8 au8Data[TX_BUF_LEN];
	fill8Data(au8Data);

	FlexCAN_Ip_Send(INST_FLEXCAN_0, TX_MB_IDX, &TxInfo, DEVICE_ID, au8Data);
}

void initBoard(void)
{
	Clock_Ip_Init(&Clock_Ip_aClockConfig[0]); // Initialize Clock
	IntCtrl_Ip_Init(&IntCtrlConfig_0); // Initialize Interrupt

	/* Initialize Port Driver */
	Siul2_Port_Ip_Init(
			NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals,
			g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);

	/* Initialize FlexCAN driver */
	FlexCAN_Ip_Init(INST_FLEXCAN_0, &FlexCAN_State0, &FlexCAN_Config0);

	// Initialize SW3 Button
	initInputPTB26();
	setInterruptCallbackForInputPTB26(sendCANmsg);

	// Initialize PIT module
	initTimer();

	initRGBOff(); // Init RGB off
}

void initCAN(const Flexcan_Ip_DataInfoType *RxInfo,
		Flexcan_Ip_MsgBuffType aRxDataBuffer[FLEXCAN_NUMBER_OF_MSG])
{

	/* Set Rx filter mask type */
	FlexCAN_Ip_SetRxMaskType(INST_FLEXCAN_0, FLEXCAN_RX_MASK_INDIVIDUAL);
	/* Set Rx individual mask value */

	uint8 totalIdsToListen = sizeof(idsToListen) / sizeof(idsToListen[0]);
	for(uint8 i = 0; i < totalIdsToListen; i ++)
	{
		FlexCAN_Ip_SetRxIndividualMask(INST_FLEXCAN_0, i, 0x7FF);
		FlexCAN_Ip_ConfigRxMb(INST_FLEXCAN_0, i, &*RxInfo, idsToListen[i]);
		FlexCAN_Ip_Receive(INST_FLEXCAN_0, i, &aRxDataBuffer[i], TRUE);
	}

	/* Start FlexCAN controller */
	FlexCAN_Ip_SetStartMode(INST_FLEXCAN_0);
	/* Enable CANPHY */
	Siul2_Dio_Ip_WritePin(CAN0_EN_PORT, CAN0_EN_PIN, 1U);
	Siul2_Dio_Ip_WritePin(CAN0_STB_PORT, CAN0_STB_PIN, 1U);
}

int main(void)
{
	initBoard();
	initCAN(&RxInfo, aRxDataBuffer);

#if ENABLE_PERIODIC_MSG
	setPeriodicTimerCallback(1000, sendCANmsg);
#endif

    for(;;)
    {
    	/* Process received Rx MessageBuffer */
    	FlexCAN_Ip_MainFunctionRead(INST_FLEXCAN_0, RX_MB_IDX);
    }

    /* De-Initialize FlexCAN driver */
    FlexCAN_Ip_Deinit(INST_FLEXCAN_0);

    return (0U);
}
