#include <msp430.h>
#include "lcd.h"

void LCD_EnablePulse()
{
    P2OUT |= LCD_EN;
    __delay_cycles(2000);
    P2OUT &= ~LCD_EN;
    __delay_cycles(2000);
}

void LCD_SendNibble(unsigned char nibble)
{
    P2OUT &= ~(BIT4|BIT5|BIT6|BIT7);
    P2OUT |= (nibble & 0xF0);
    LCD_EnablePulse();
}

void LCD_command(unsigned char cmd)
{
    P2OUT &= ~LCD_RS;

    LCD_SendNibble(cmd);
    LCD_SendNibble(cmd<<4);

    __delay_cycles(3000);
}

void LCD_write_char(unsigned char data)
{
    P2OUT |= LCD_RS;

    LCD_SendNibble(data);
    LCD_SendNibble(data<<4);

    __delay_cycles(3000);
}

void LCD_write_string(char *str)
{
    while(*str)
        LCD_write_char(*str++);
}

void LCD_clear()
{
    LCD_command(0x01);
    __delay_cycles(5000);
}

void LCD_set_cursor(unsigned char row,unsigned char col)
{
    if(row==0)
        LCD_command(0x80+col);
    else
        LCD_command(0xC0+col);
}

void LCD_init()
{
    P2DIR |= BIT0|BIT1|BIT4|BIT5|BIT6|BIT7;

    P2OUT &= ~(BIT0|BIT1|BIT4|BIT5|BIT6|BIT7);

    __delay_cycles(50000);

    LCD_SendNibble(0x30);
    __delay_cycles(10000);

    LCD_SendNibble(0x30);
    __delay_cycles(10000);

    LCD_SendNibble(0x30);
    __delay_cycles(10000);

    LCD_SendNibble(0x20);
    __delay_cycles(10000);

    LCD_command(0x28);

    LCD_command(0x0C);

    LCD_command(0x06);

    LCD_command(0x01);

    __delay_cycles(10000);
}