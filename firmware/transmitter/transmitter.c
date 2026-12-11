#include <msp430.h>
#include "uart.h"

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

void UART_SendChar(char c)
{
    while (!(IFG2 & UCA0TXIFG));
    UCA0TXBUF = c;
}

void UART_SendString(char *str) {
  while (*str) {
    UART_SendChar(*str++);
	__delay_cycles(10000);
  }
}