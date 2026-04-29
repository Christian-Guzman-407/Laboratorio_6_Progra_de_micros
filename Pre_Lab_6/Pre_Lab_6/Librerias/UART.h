/*
 * UART.h
 *
 * Created: 21/04/2026 04:08:58 p. m.
 *  Author: Christian
 */ 


#ifndef UART_H_
#define UART_H_
#include <avr/io.h>
void initUART(uint16_t ubrr);
void UART_writeChar(char c);
void UART_writeString(char* string);

#endif /* UART_H_ */