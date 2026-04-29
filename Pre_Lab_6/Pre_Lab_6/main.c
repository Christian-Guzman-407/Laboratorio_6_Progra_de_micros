/*
 * Pre_Lab_6.c
 *
 * Created: 21/04/2026 03:42:21 p. m.
 * Author : Christian
 */ 
/****************************************/
// Encabezado (Libraries)
#include <avr/io.h>
#include <stdint.h>
#include <avr/interrupt.h>
#include "Librerias/UART.h"
#include "Librerias/ASCII.h"

#include <avr/pgmspace.h>

const char ascii_art[] PROGMEM =
"Mambo!\n"
"   .-=.\n"
"   .*=*+.\n"
"... etc ...\n";

#define F_CPU 16000000UL
#define BAUD 9600
#define UBRR ((F_CPU/16/BAUD)-1)
/****************************************/
// Function prototypes
void UART_writeString_P(const char *progmem_s);
/****************************************/
// Main Function
int	main(void)
{
	initUART(UBRR);
	initASCII();
	UART_writeString_P(PSTR("Mambo! \n"));
	sei();
	while (1)
	{
	}
}
/****************************************/
// NON-Interrupt subroutines
void UART_writeString_P(const char *progmem_s)
{
	char c;
	while ((c = pgm_read_byte(progmem_s++)))
	{
		UART_writeChar(c);
	}
}
/****************************************/
// Interrupt routines
ISR(USART_RX_vect)
{
	uint8_t data = UDR0;
	UART_writeChar(data);
	write_ASCII(data);
}