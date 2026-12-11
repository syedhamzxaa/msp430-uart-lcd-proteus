#ifndef UART_H
#define UART_H

void UART_Init(void);
void UART_SendChar(char c);
void UART_SendString(char *str);
char UART_ReceiveChar(void);
void UART_ReceiveString(char *buffer, unsigned int maxLen);

#endif