/*
 * ADC.h
 *
 * Created: 17/05/2026 6:57:44
 *  Author: WSami
 */ 


#ifndef ADC_LIB_H_
#define ADC_LIB_H_

#include <avr/io.h>

void ADC_Init(void);
uint8_t ADC_Read(uint8_t canal);

#endif