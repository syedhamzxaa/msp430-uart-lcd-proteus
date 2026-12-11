#include "lcd.h"

void LCD_command(unsigned char cmd) {
    P1OUT = cmd;
    P2OUT &= ~LCD_RS;
    P2OUT |= LCD_EN;
    __delay_cycles(5000);
    P2OUT &= ~LCD_EN;
    __delay_cycles(5000);
}

void LCD_init(void) {
    P1DIR = 0xFF;
    P2DIR |= LCD_EN | LCD_RS;
    __delay_cycles(50000);
    LCD_command(0x38);
    __delay_cycles(5000);
    LCD_command(0x0C);
    __delay_cycles(5000);
    LCD_command(0x06);
    __delay_cycles(5000);
    LCD_command(0x01);
    __delay_cycles(30000);   // clear display needs a much longer recovery time
}

void LCD_write_char(unsigned char data) {
    P1OUT = data;
    P2OUT |= LCD_RS;
    P2OUT |= LCD_EN;
    __delay_cycles(5000);
    P2OUT &= ~LCD_EN;
    __delay_cycles(5000);
}

void LCD_write_string(char *str) {
    while (*str) {
        LCD_write_char(*str++);
    }
}

void LCD_clear(void) {
    LCD_command(0x01);
    __delay_cycles(30000);   // same longer recovery time here too
}

void LCD_set_cursor(unsigned char row, unsigned char col) {
    unsigned char address;
    if (row == 0)
        address = 0x80 + col;
    else
        address = 0xC0 + col;
    LCD_command(address);
    __delay_cycles(5000);
}