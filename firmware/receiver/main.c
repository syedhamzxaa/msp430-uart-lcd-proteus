#include <msp430.h>
#include "uart.h"
#include "lcd.h"

int main(void)
{

    WDTCTL = WDTPW | WDTHOLD;

    BCSCTL1 = CALBC1_1MHZ;
    DCOCTL  = CALDCO_1MHZ;

    UART_Init();
    LCD_init();
    LCD_clear();
    LCD_write_string("Waiting...");
	 __delay_cycles(50000);

	char rxBuffer[20];      

	while (1)
	{
		UART_ReceiveString(rxBuffer, sizeof(rxBuffer));

		//LCD_clear();
		LCD_set_cursor(0,0);
		LCD_write_string(rxBuffer);

		__delay_cycles(50000);
	}
}