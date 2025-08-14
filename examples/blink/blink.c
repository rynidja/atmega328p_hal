#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif 

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <util/delay.h>
#include <hal/gpio.h>


// Let's define PB5 as LED
// we can use this:
#define LED DEFINE_PIN(B, 5)

// Or this 
// > this one allows interfacing multiples pins of the same
// port at the same time (using the bitwise OR operator)
#define LED_PORT GPIO_PORTB
#define LED_PIN 5 // or PB5
#define LED_MASK (1 << LED_PIN)


void main(void) 
{
        // set the LED to output
        gpio_setup(LED, GPIO_OUTPUT);
        // or:
        // gpio_setup(LED_PORT, LED_MASK, GPIO_OUTPUT);

        while (1) {
                // toggle it!
                gpio_toggle(LED);
                // same here, we can use
                // gpio_toggle(LED_PORT, LED_MASK);
                _delay_ms(500);
        }
}
