/*
 * ASCII.c
 *
 * Created: 21/04/2026 04:19:15 p. m.
 *  Author: Christian
 */ 
#include <avr/io.h>
#include "ASCII.h"

void initASCII()
{
	DDRD |= 0b11111100;
	DDRB |= 0b00000011;
}
void write_ASCII(uint8_t valor)
{
	PORTD = (PORTD & 0b00000011) | (valor << 2);
	PORTB = (PORTB & 0b11111100) | (valor >> 6);
}