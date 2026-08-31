
#include "S32K312.h"

#define SIUL2_MSCR_SSS(x) \
    ( SIUL2_MSCR_SSS_0((x) & 0x01U)       | \
      SIUL2_MSCR_SSS_1(((x) >> 1) & 0x01U)| \
      SIUL2_MSCR_SSS_2(((x) >> 2) & 0x01U))


#define LED_RED      29U

// Frecuencia del reloj del PIT después del reset
#define PIT_CLOCK      48000000UL

// Periodo de 500 ms
#define PIT_PERIOD_MS  1000UL

int main(void)
{
    /*-----------------------------------------
      Configurar LED
    -----------------------------------------*/

    IP_SIUL2->MSCR[LED_RED] =SIUL2_MSCR_OBE(1) |SIUL2_MSCR_SSS(0);

    IP_SIUL2->GPDO29 = 0;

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

    IP_PIT_0->TIMER[0].LDVAL =(PIT_CLOCK / 1000UL) * PIT_PERIOD_MS - 1UL;

    /*-----------------------------------------
      Arrancar temporizador
    -----------------------------------------*/

    IP_PIT_0->TIMER[0].TCTRL = PIT_TCTRL_TEN(1);

    /*-----------------------------------------
      Bucle principal
    -----------------------------------------*/

    while (1)
    {
        if (IP_PIT_0->TIMER[0].TFLG & PIT_TFLG_TIF_MASK)
        {
            // Limpiar bandera
            IP_PIT_0->TIMER[0].TFLG = PIT_TFLG_TIF_MASK;

            // Cambiar estado del LED
            IP_SIUL2->GPDO29 ^= 1U;
        }
    }
    return 0;
}
