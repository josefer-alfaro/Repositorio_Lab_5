/*
 * PWM2.h
 *
 * Created: 13/04/2026 17:55:20
 *  Author: josef
 */ 


#ifndef PWM2_H_
#define PWM2_H_
#include <avr/io.h>


#define no_invertido 0
#define invertido 1
#define phasePWM 1
#define fastPWM 0



void initPWM2A(uint8_t invert, uint8_t modo, uint16_t prescaler);
void initPWM2B(uint8_t invert, uint8_t modo, uint16_t prescaler);
void updateDutyCycle2A(uint8_t duty);
void updateDutyCycle2B(uint8_t duty);




#endif /* PWM2_H_ */