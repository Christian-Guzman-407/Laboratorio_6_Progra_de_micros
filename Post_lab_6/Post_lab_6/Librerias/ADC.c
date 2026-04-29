/*
 * ADC.c
 *
 * Created: 16/04/2026 06:33:40 p. m.
 *  Author: Christian
 */ 

#include "ADC.h"
void initADC(void)
{
	// Borrar ADMUX
	ADMUX	= 0;
	// Vref = AVcc; Justificación a la izquierda; ADC = ADC0, ADC1 y ADC2
	ADMUX	|=	(1<<REFS0);
	// Borrar ADCSRA
	ADCSRA	= 0;
	// Habilitar ADC y Prescaler = 128 -> 16MHz / 128 = 125kHz
	ADCSRA = (1<<ADEN) | (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);
}
uint16_t readADC(uint8_t channel)
{
	// Filtro para que el canal solo sea en donde deceamos
	channel &= 0x07;

	ADMUX = (ADMUX & 0xF0) | channel;
	
	ADCSRA |= (1 << ADSC);
	
	while (ADCSRA & (1 << ADSC)); // Espera a que la toma de medición se termine
	
	return ADC;
}