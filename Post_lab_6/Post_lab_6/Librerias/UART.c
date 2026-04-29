/*
 * UART.c
 *
 * Created: 21/04/2026 04:09:12 p. m.
 *  Author: Christian
 */ 
#include "UART.h"
#include <avr/io.h>

void initUART(uint16_t ubrr)
{
	// Configurar pines
	DDRD &= ~(1<<DDD0); // D0 = RX -> entrada
	DDRD |= (1<<DDD1); // D1 = Tx -> salida
	
	// Configuración UART
	UCSR0A = 0;
	UCSR0B = (1<<RXCIE0) | (1<<RXEN0) | (1<<TXEN0);
	// Modo asíncrono, sin paridad, 1 stop bit, 8 data bits
	UCSR0C = (1<<UCSZ01) | (1<<UCSZ00);
	// Cargar UBRR0
	UBRR0 = ubrr;
}
void UART_writeChar(char c)
{
	while(!(UCSR0A & (1<<UDRE0)));
	UDR0 = c;
}
void UART_writeString(char* string)
{
	for(uint8_t i=0; *(string + i) != '\0'; i++)
	{
		UART_writeChar(string[i]);
	}
}