#include <msp430.h>

void UART_init(void) {
    UCA0CTL1 |= UCSWRST;
    UCA0CTL1 |= UCSSEL_2;
    UCA0BR0 = 208;
    UCA0BR1 = 0;
    UCA0MCTL = UCBRS_3;
    P3SEL |= BIT4 + BIT5;
    P3DIR |= BIT4;
    UCA0CTL1 &= ~UCSWRST;
}

void UART_sendChar(char c) {
    while (!(IFG2 & UCA0TXIFG));
    UCA0TXBUF = c;
}

void UART_sendString(char *str) {
    while (*str) {
        UART_sendChar(*str++);
    }
    UART_sendChar('\0');
}

int main(void) {
    WDTCTL = WDTPW | WDTHOLD;

    BCSCTL1 = CALBC1_1MHZ;
    DCOCTL  = CALDCO_1MHZ;

    UART_init();

    volatile long i;
    while (1) {
        UART_sendString("HELLO MSP430");
        for (i = 0; i < 500000; i++);
    }
}