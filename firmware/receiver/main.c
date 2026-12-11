#include <msp430.h>
#include "lcd.h"

void UART_init(void) {
    UCA0CTL1 |= UCSWRST;
    UCA0CTL1 |= UCSSEL_2;
    UCA0BR0 = 185;
    UCA0BR1 = 0;
    UCA0MCTL = UCBRS_2;
    P3SEL |= BIT4 + BIT5;
    UCA0CTL1 &= ~UCSWRST;
}

char UART_receiveChar(void) {
    while (!(IFG2 & UCA0RXIFG));
    return UCA0RXBUF;
}

void main(void) {
    WDTCTL = WDTPW | WDTHOLD;

    BCSCTL1 = 0x8F;
    DCOCTL  = 0xFF;

    LCD_init();
    UART_init();

    P4DIR |= BIT0;

    LCD_set_cursor(0, 0);
    LCD_write_string("Waiting...");

    char buffer[17];
    unsigned char index_ = 0;

    while (1) {
        char c = UART_receiveChar();
        P4OUT ^= BIT0;

        if (c == '\0') {
            buffer[index_] = '\0';
            LCD_clear();
            LCD_set_cursor(0, 0);
            LCD_write_string(buffer);
            index_ = 0;
        } else if (index_ < 16) {
            buffer[index_++] = c;
        }
    }
}