#ifndef LCD_H_
#define LCD_H_

#include <msp430.h>

#define LCD_RS     BIT0
#define LCD_EN     BIT1

void LCD_init(void);
void LCD_command(unsigned char cmd);
void LCD_write_char(unsigned char data);
void LCD_write_string(char *str);
void LCD_clear(void);
void LCD_set_cursor(unsigned char row,unsigned char col);

#endif