#include "S32K312.h"
#include "core_cm7.h"

#define SIUL2_MSCR_SSS(x) (SIUL2_MSCR_SSS_0((x) & 0x01U)| SIUL2_MSCR_SSS_1(((x) >> 1) & 0x01U)| \
                          SIUL2_MSCR_SSS_2(((x) >> 2) & 0x01U))

#define LED_RED      29U

// Frecuencia del reloj del PIT después del reset
//Por defult: AIPS_SLOW_CLK, FIRC=48 MHz, divisor entre 2 (valor + 1)
#define PIT_CLOCK      24000000UL

// Periodo de 500 ms
#define PIT_PERIOD_MS  1000UL

int main(void)
{
    /*-----------------------------------------
      Configurar LED
    -----------------------------------------*/

    IP_SIUL2->MSCR[LED_RED] = SIUL2_MSCR_OBE(1) | SIUL2_MSCR_SSS(0);

    IP_SIUL2->GPDO29 = 0;

    //NVIC_SetPriority(LPUART6_IRQn,3);
    //__enable_irq();

    /*-----------------------------------------
      Habilitar reloj del PIT
      (Agregar el PCC correspondiente)
    -----------------------------------------*/

    /*-----------------------------------------
      Habilitar módulo PIT
    -----------------------------------------*/

    IP_PIT_0->MCR = 0;

    /*-----------------------------------------
      Cargar periodo
    -----------------------------------------*/

    IP_PIT_0->TIMER[0].LDVAL = (PIT_CLOCK / 1000UL) * PIT_PERIOD_MS - 1UL;
    							//240 (10 us)

    /*-----------------------------------------
      Arrancar temporizador
    -----------------------------------------*/

    IP_PIT_0->TIMER[0].TCTRL = PIT_TCTRL_TEN(1)+ PIT_TCTRL_TIE(1); //Habilitador de la interrupcion en el timer

    NVIC_EnableIRQ(PIT0_IRQn);  // Habilitardor en la interrupcion en el NVIC
    //NVIC->ISER[(((uint32_t)PIT0_IRQn) >> 5UL)] = (uint32_t)(1UL << (((uint32_t)PIT0_IRQn) & 0x1FUL));

    /*-----------------------------------------
      Bucle principal
    -----------------------------------------*/

    while (1);
    return 0;
}

#define __INTERRUPT_PIT0  __attribute__ ((interrupt ("PIT0")))
__INTERRUPT_PIT0 void PIT0_Handler(void)
{
    IP_PIT_0->TIMER[0].TFLG = PIT_TFLG_TIF_MASK;		//Clear flag

    IP_SIUL2->GPDO29 ^= 1U;								//Toggle
}
