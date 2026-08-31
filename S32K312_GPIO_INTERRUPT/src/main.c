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



#define __INTERRUPT_SIUL_1  __attribute__ ((interrupt ("SIUL1")))
__INTERRUPT_SIUL_1 void SIUL_1_Handler(void)
//void SIUL_1_Handler(void)
{
    if ((IP_SIUL2->DISR0 & SIUL2_DISR0_EIF13_MASK) != 0U)		//External Interrupt Flag
    {
        /*
         * Limpiar bandera
         */
        IP_SIUL2->DISR0 = SIUL2_DISR0_EIF13_MASK;


        /*
         * ============================================
         * AQUÍ se ejecuta el código de la interrupción
         * ============================================
         */

    }
}

int main(void)
{
    // PTA30 como GPIO de salida. Sheet 12 Schematic
	IP_SIUL2->MSCR[30] = SIUL2_MSCR_OBE(1)| SIUL2_MSCR_SSS(0); // GPIO Page 424 Reference Manual
					//S32K312_IOMUX.xlsx

	//GPIO_Init_PTA30_Output();

	// PTB26 como GPIO de entrada. Sheet 12 Schematic SW 3. Error en la figura
	IP_SIUL2->MSCR[58] = SIUL2_MSCR_IBE(1)| SIUL2_MSCR_SSS(0); 					// GPIO Page 424 Reference Manual
	IP_SIUL2->IMCR[541-512] = SIUL2_MSCR_SSS(2); 								// Excel EIRQ 13
	IP_SIUL2->IREER0 &= ~SIUL2_IREER0_IREE13_MASK;  							//Deshabilita rising edge
    IP_SIUL2->IFEER0 |=SIUL2_IFEER0_IFEE13_MASK;    							//Habilita falling edge
    IP_SIUL2->DIRSR0 &= ~SIUL2_DIRSR0_DIRSR13_MASK;								//Selecciona IRQ, no DMA request
    IP_SIUL2->DISR0 = SIUL2_DISR0_EIF13_MASK;									//Limpia bandera pendiente
    IP_SIUL2->DIRER0 |=SIUL2_DIRER0_EIRE13_MASK;								//Habilita EIRQ 13
    NVIC_EnableIRQ(SIUL_1_IRQn);												//Page 306 Reference Manual
    __enable_irq();   //NVIC: Nested Vector Interrupt Controller

    while(1)
    {
        // LED ON (activo en bajo)
    	//do{} while (IP_SIUL2->GPDI58 == 0);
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
