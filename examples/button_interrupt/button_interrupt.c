#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif 

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <util/delay.h>
#include <hal/gpio.h>
#include <hal/exti.h>


#define LED DEFINE_PIN(B, 5)
#define BUTTON DEFINE_PIN(D, 2)



void main(void) 
{
        gpio_setup(LED, GPIO_OUTPUT);
        gpio_setup(BUTTON, GPIO_INPUT_PULLUP);

        // trigget the intrrupt when button is released
        // EXTI0(aka INT0) is mapped to PD2
        exti_setup(EXTI0, TRIGGER_RISING);

        // enable the interrupt
        exti_enable(EXTI0);

        // enable intrrupts
        sei();

        while (1) {
        }
}

// declare the EXTI0 ISR
ISR(INT0_vect) {
        gpio_toggle(LED);
}
