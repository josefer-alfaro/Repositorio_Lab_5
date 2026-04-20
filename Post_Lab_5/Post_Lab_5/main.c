/*
 * PreLab 5.c
 *
 * Created: 11/04/2026 20:54:08
 * Author: José Alfaro 
 * Description: Prelab 5
 */
/****************************************/
// Encabezado (Libraries)
#include <avr/io.h>
#include <avr/interrupt.h>
#include "PWM1.h"
#include "PWM2.h"
#include "PWM0.h"

/****************************************/
//Variables Globales
volatile uint8_t valor_ADC0 = 0;
volatile uint8_t valor_ADC1 = 0;
volatile uint8_t valor_ADC2 = 0;
volatile uint8_t ADC_leido = 0;
/****************************************/
// Function prototypes
void setup();
void initADC6();
void initTMR0();
/****************************************/
// Main Function
int main(void)
{
	cli();
	setup();
	initADC6();
	initPWM1A(no_invertido, fastPWM_ICR1_top, 8); //INDICAMOS LA CONFIGURACIÓN DEL TIMER1 PARA EL PWM
	initPWM2A(no_invertido, fastPWM, 64);	//INDICAMOS LA CONFIGURACIÓN DEL TIMER2 PARA EL PWM
	initTMR0();
	ICR1 = 2499; //COLOCAMOS EL VALOR TOP DEL PERIODO
	OCR1A = 188;
	sei();
	/* Replace with your application code */
	while (1)
	{
		/*AQUÍ LE CARGAMOS EL VALOR A NUESTRA FUNCIÓN DE LA LIBRERÍA, 
		QUE SERÍA SOLO CARGARLE UN VALOR AL OCRxA*/
		
		updateDutyCycle1A(50 + ((float)valor_ADC1 * 1.0313)); //ESTA ES LA FORMULA PARA EL MAPEO 
		updateDutyCycle0A(valor_ADC0);
		updateDutyCycle2A(7.7 + ((float)valor_ADC2 * 0.1215)); //ESTA ES LA FORMULA PARA EL MAPEO
	}	
}
/****************************************/
// NON-Interrupt subroutines
void initADC6()
{
	ADMUX = 0;
	//aref = AVcc; Justificación a la izquierda; Selección de ADC6
	ADMUX |= (1<<REFS0)|(1<<ADLAR)|(1<<MUX1)|(1<<MUX2);
	ADCSRA = 0;
	//AQUI HABILITAMOS ADC, PRESCALER, INTERRUPCIÓN Y EMPEZAMOS CONVERSIÓN
	ADCSRA = (1<<ADEN)|(1<<ADIE)|(1<<ADPS1)|(1<<ADPS0)|(1<<ADSC);
}
void setup()
{
	//PRESCALADO PRINCIPAL DE 16MHz / 16 = 1MHz 
	CLKPR = (1<<CLKPCE);
	CLKPR = (1<<CLKPS2);

}
void initTMR0()
{
	/*AL HACERLO MANUAL, TENEMOS QUE INDICAR QUE ES SALIDA, CON UN PRESCALADO DE 64 Y ACTIVAMOS 
	INTERRUPCIÓN DE OVERFLOW (255) Y LA DE COMPARE MATCH*/
	DDRB	|= (1<<DDB0);
	PORTB	&= ~(1<<PORTB0);
	
	TCCR0A	= 0;
	TCCR0B	= (1<<CS01) | (1<<CS00);
	TIMSK0	= (1<<OCIE0A) | (1<<TOIE0);
}
/****************************************/
// Interrupt routine
ISR(ADC_vect)
{
	uint8_t ADC_leido = ADMUX & 0x0F; //MÁSCARA PARA SOLO DEJAR LOS PINES QUE INDICAN EL PIN
	switch(ADC_leido)
	{
		case 6:
		
			valor_ADC1 = ADCH; //COMO SABEMOS QUE ES EL ADC6, LE CARGAMOS EL VALOR DEL ADC 
			ADMUX &= ~((1<<MUX3)|(1<<MUX2)|(1<<MUX1)|(1<<MUX0));//LIMPIAMOS LOS REGISTROS DEL PIN
			ADMUX |= 7; //INDICAMOS EL PIN QUE SE LE ASIGNARIA EL ADC EN LA PROXIMA INTERRUPCIÓN 
			break;
		case 7:
			valor_ADC2 = ADCH;
			ADMUX &= ~((1<<MUX3)|(1<<MUX2)|(1<<MUX1)|(1<<MUX0));
			ADMUX |= 5;	
			break;
	
		case 5: 
			valor_ADC0 = ADCH;
			ADMUX &= ~((1<<MUX3)|(1<<MUX2)|(1<<MUX1)|(1<<MUX0));
			ADMUX |= 6;
			break;

	}

	ADCSRA |= (1<<ADSC); //INDICAMOS QUE VUELVA A EMPEZAR LA CONVERSIÓN
}

ISR(TIMER0_OVF_vect)
{
	PORTB |= (1<<PORTB0); //SI HAY OVERFLOW QUEREMOS QUE INICIE CON UN 1 LÓGICO 
}

ISR(TIMER0_COMPA_vect)
{
	PORTB &= ~(1<<PORTB0); //CUANDO EL COMPARE MATCH OCURRA, QUEREMOS QUE LA SALIDA SEA UN 0 LÓGICO
}
