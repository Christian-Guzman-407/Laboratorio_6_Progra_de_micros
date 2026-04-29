/*
 * ADC.h
 *
 * Created: 16/04/2026 06:33:25 p. m.
 *  Author: Christian
 */ 


#ifndef ADC_H_
#define ADC_H_
#include <avr/io.h>
void initADC(void);
uint16_t readADC(uint8_t vigilanty);


#endif /* ADC_H_ */