/*
 * PWM2.c
 *
 * Created: 13/04/2026 17:55:01
 *  Author: josef
 */ 

#include "PWM2.h"

void initPWM2A(uint8_t invert, uint8_t modo, uint16_t prescaler)
{
	//CONFIGURAMOS COMO SALIDAS A PORTB3 . OCR2A = PB3
	DDRB |= (1<<DDB3);
	
	TCCR2A = 0;
	TCCR2B = 0;
	
	if (invert)
	{
		TCCR2A |= (1<<COM2A1)|(1<<COM2A0); //INVERTIDO
	}
	else
	{
		TCCR2A |= (1<<COM2A1); // NO INVERTIDO
	}

	if (modo)
	{
		TCCR2A |= (1<<WGM20);
	
	}
	else 
	{
		TCCR2A |= (1<<WGM20)|(1<<WGM21);		
	}
	
	switch(prescaler)
	{
		case 1:
			TCCR2B |= (1<<CS20);
			break;
		case 8:
			TCCR2B |= (1<<CS21);
			break;
		case 32:
			TCCR2B |= (1<<CS21)|(1<<CS20);			
			break;
		case 64:
			TCCR2B |= (1<<CS22);
			break;
		case 128:
			TCCR2B |= (1<<CS22)|(1<<CS20);
			break;
		case 256:
			TCCR2B |= (1<<CS22)|(1<<CS21);
			break;
		case 1024:
			TCCR2B |= (1<<CS22)|(1<<CS21)|(1<<CS20);
			break;
		default:
			TCCR2B |= (1<<CS20);
			break;
	}
}

void initPWM2B(uint8_t invert, uint8_t modo, uint16_t prescaler)
{
	//CONFIGURAMOS COMO SALIDAS A PORTD6 . OCR0A = PD6
	DDRD |= (1<<DDD3);
	
	TCCR2A &= ~((1<<COM2B1)|(1<<COM2B0));
	TCCR2B = 0;
	
	if (invert)
	{
		TCCR2A |= (1<<COM2B1)|(1<<COM2B0); //INVERTIDO
	}
	else
	{
		TCCR2A |= (1<<COM2B1); // NO INVERTIDO
	}

	if (modo)
	{
		TCCR2A |= (1<<WGM20);
		TCCR2B |= (1<<WGM22);
	}
	else
	{
		TCCR2A |= (1<<WGM20)|(1<<WGM21);
		TCCR2B |= (1<<WGM22);
	}
	
	switch(prescaler)
	{
		case 1:
		TCCR2B |= (1<<CS20);
		break;
		case 8:
		TCCR2B |= (1<<CS21);
		break;
		case 32:
		TCCR2B |= (1<<CS21)|(1<<CS20);
		break;
		case 64:
		TCCR2B |= (1<<CS22);
		break;
		case 128:
		TCCR2B |= (1<<CS22)|(1<<CS20);
		break;
		case 256:
		TCCR2B |= (1<<CS22)|(1<<CS21);
		break;
		case 1024:
		TCCR2B |= (1<<CS22)|(1<<CS21)|(1<<CS20);
		break;
		default:
		TCCR2B |= (1<<CS20);
		break;
	}
}
void updateDutyCycle2A(uint8_t duty)
{
	OCR2A = duty;
}
void updateDutyCycle2B(uint8_t duty)
{
	OCR2B = duty;
}
