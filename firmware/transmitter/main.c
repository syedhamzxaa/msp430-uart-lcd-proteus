#include <msp430.h>
#include "uart.h"

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;  // Stop watchdog timer

    BCSCTL1 = CALBC1_1MHZ;     // Set DCO to 1MHz
    DCOCTL  = CALDCO_1MHZ;

    UART_Init();

    while (1)
    {
        UART_SendString("Hello World!\r\n");
        __delay_cycles(1000000);
    }
}