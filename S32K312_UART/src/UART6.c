#include "UART6.h"
#include "S32K312.h"
#include "core_cm7.h"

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

void UART6_Init(void)
{

    /* Page 2 Schematics
     * TX PTA16 143
     * RX PTA15 145
     *
     * S32K312_IOMUX.xls S32K312_IO Signal Table Tab
     * PTA16 SIUL_MSCR16 = 5 LPUART6_TX
     * PTA15 SIUL_IMCR705= 2 LPUART6_RX
     * */

    IP_SIUL2->MSCR[16] = SIUL2_MSCR_SSS(5)| SIUL2_MSCR_OBE_MASK; //Chapter 10

    IP_SIUL2->MSCR[15]= 1 + SIUL2_MSCR_IBE_MASK;	  	// No esta documentado
    IP_SIUL2->IMCR[705-512] = SIUL2_MSCR_SSS(2); 		//

    // Salir de Power Down

	IP_MC_ME->PRTN1_COFB2_CLKEN |= MC_ME_PRTN1_COFB2_CLKEN_REQ80(1);  //Page 1740 (1745)

	IP_MC_ME->PRTN1_PUPD = 1;

	IP_MC_ME->CTL_KEY = 0x5AF0;
	IP_MC_ME->CTL_KEY = 0xA50F;

	while (IP_MC_ME->PRTN0_PUPD)
	{
		//definir un time out
	}

    /*-------------------------------------------------------
      1. Deshabilitar TX y RX
    -------------------------------------------------------*/
    IP_LPUART_6->CTRL = 0;

    /*-------------------------------------------------------
      2. Configurar baudrate
         Default: FIRC 48 MHZ, DIV=2
         Clock UART =  24 MHz
         Baud = 115200

         SBR = 24MHz/(16*115200)=13.02
    -------------------------------------------------------*/

    IP_LPUART_6->BAUD =LPUART_BAUD_OSR(15) | LPUART_BAUD_SBR(13);  //(15 << 24) | (13);      /* OSR =16 */

    /*-------------------------------------------------------
      3. 8N1
    -------------------------------------------------------*/

    IP_LPUART_6->CTRL = 0;

    /*-------------------------------------------------------
      4. Habilitar TX y RX
    -------------------------------------------------------*/

    IP_LPUART_6->CTRL |= LPUART_CTRL_TE(1)+LPUART_CTRL_RE(1)+LPUART_CTRL_RIE(1); //LPUART_CTRL_TE_MASK | LPUART_CTRL_RE_MASK;

    NVIC_EnableIRQ(LPUART6_IRQn);
    //NVIC->ISER[(((uint32_t)LPUART6_IRQn ) >> 5UL)] = (uint32_t)(1UL << (((uint32_t)LPUART6_IRQn) & 0x1FUL));
}

void UART6_SendChar(char c)
{
    while(!(IP_LPUART_6->STAT & LPUART_STAT_TDRE_MASK));

    IP_LPUART_6->DATA = c;
}

void UART6_SendString(const char *s)
{
while(*s)
    {
        UART6_SendChar(*s++);
    }
}

char UART6_GetChar(void)
{
    while(!(IP_LPUART_6->STAT & LPUART_STAT_RDRF_MASK));

    return (char)IP_LPUART_6->DATA;
}

#define __INTERRUPT_LPUART6  __attribute__ ((interrupt ("LPUART6")))
__INTERRUPT_LPUART6 void LPUART6_Handler(void)
{
	UART6_SendChar(IP_LPUART_6->DATA+1);
}
