#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif 

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <util/delay.h>
#include <hal/gpio.h>


#define LED_PIN PB5



void main(void) 
{
        set_output(LED_PIN);

        while (1) {
                toggle_pin(LED_PIN);
                _delay_ms(1000);
        }
}
