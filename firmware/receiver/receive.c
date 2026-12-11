#include <msp430.h>
#include "uart.h"

char UART_ReceiveChar(void)
{
    while (!(IFG2 & UCA0RXIFG));
    return UCA0RXBUF;
}

void UART_ReceiveString(char *buffer, unsigned int maxLen)
{
    unsigned int i = 0;
    char c;

    while (i < (maxLen - 1))
    {
        c = UART_ReceiveChar();

        // Stop on Enter
        if (c == '\r' || c == '\n')
            break;

        buffer[i++] = c;
    }

    buffer[i] = '\0';
}

void UART_Init(void)
{
	  // Configure UART pins
	  P3SEL |= BIT4 + BIT5; // P3.4 = TXD, P3.5 = RXD,

	  // Configure UART
	  UCA0CTL1 |= UCSWRST;

	  UCA0CTL1 |= UCSSEL_2; // SMCLK
	  UCA0BR0 = 104;        // 1MHz / 9600 = 104.166
	  UCA0BR1 = 0;
	  UCA0MCTL = UCBRS_1;

	  UCA0CTL1 &= ~UCSWRST;
}