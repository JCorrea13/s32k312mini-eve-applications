#include "S32K312.h"
#include "core_cm7.h"

/******************************************************************************
 * GPIO Bare Metal
 * S32K312
 ******************************************************************************/
#define SIUL2_MSCR_SSS(x) (SIUL2_MSCR_SSS_0((x) & 0x01U)|SIUL2_MSCR_SSS_1(((x) >> 1) & 0x01U)\
		                  |SIUL2_MSCR_SSS_2(((x) >> 2) & 0x01U))

/*void GPIO_Init_PTA30_Output(void)
{
    // GPIO function (SSS = 0)
    // Output Buffer Enable
    IP_SIUL2->MSCR[30]=
          SIUL2_MSCR_SSS(0)
        | SIUL2_MSCR_OBE_MASK;
}*/


void GPIO_Set_PTA30(void)
{
    IP_SIUL2->GPDO30 = 1U;
}

void GPIO_Clear_PTA30(void)
{
	IP_SIUL2->GPDO30 = 0U;
}

void GPIO_Toggle_PTA30(void)
{
	IP_SIUL2->GPDO30 ^= 1U;
}

uint8_t GPIO_Read_PTA30(void)
{
    return (uint8_t)IP_SIUL2->GPDI30;
}

static void Delay(volatile uint32_t t)
{
    while(t--)
    {
        __asm volatile("nop");
    }
}


int main(void)
{
    // PTA30 como GPIO de salida. Sheet 12 Schematic
	IP_SIUL2->MSCR[30] = SIUL2_MSCR_OBE(1)| SIUL2_MSCR_SSS(0); // GPIO Page 424 Reference Manual
					//S32K312_IOMUX.xlsx

	//GPIO_Init_PTA30_Output();


    while(1)
    {
        // LED ON (activo en bajo)
        IP_SIUL2->GPDO30 = 0U;			//Page 439 Reference Manual

        Delay(500000);

        // LED OFF
        IP_SIUL2->GPDO30 = 1U;

        Delay(500000);

        //Toggle//
        /*GPIO_Toggle_PTA30();

        Delay(500000);
        */
    }
    return 0;
}
