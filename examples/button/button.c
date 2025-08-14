#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif 

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <util/delay.h>
#include <hal/gpio.h>


#define LED DEFINE_PIN(B, 5)
#define BUTTON DEFINE_PIN(D, 2)



void main(void) 
{
        // set the LED to output
        gpio_setup(LED, GPIO_OUTPUT);
        gpio_setup(BUTTON, GPIO_INPUT_PULLUP);

        while (1) {
                if (!gpio_read(BUTTON)) {
                        gpio_set(LED);
                } else {
                        gpio_clear(LED);
                }
        }
}
