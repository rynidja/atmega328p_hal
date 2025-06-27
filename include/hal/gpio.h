#ifndef __HAL_GPIO__
#define __HAL_GPIO__

#include <avr/io.h>

#ifdef __AVR_ATmega328P__
#include <hal/atmega328p/gpio.h>
#else
#error "MCU Not Implemented!"
#endif



/* helper macros */
#define GET_PORT_REGISTER(pin) PORT_##pin
#define GET_DDR_REGISTER(pin) DDR_##pin
#define GET_PIN_REGISTER(pin) PIN_##pin
#define GET_BIT_NUMBER(pin) BIT_##pin


/* GPIO macros */
#define set_input(pin) (GET_DDR_REGISTER(pin) &= ~(1 << GET_BIT_NUMBER(pin)))
#define set_output(pin) (GET_DDR_REGISTER(pin) |= (1 << GET_BIT_NUMBER(pin)))

#define set_pullup(pin) (GET_PORT_REGISTER(pin) |= (1 << GET_BIT_NUMBER(pin)))
#define clear_pullup(pin) (GET_PORT_REGISTER(pin) &= ~(1 << GET_BIT_NUMBER(pin)))
#define set_all_pullups()  (MCUCR &= ~(1 << PUD))
#define clear_all_pullups() (MCUCR |= (1 << PUD))

#define read_pin(pin)  (unsigned char)(GET_PIN_REGISTER(pin) & (1 << GET_BIT_NUMBER(pin))
#define set_pin(pin) (GET_PORT_REGISTER(pin) |= (1 << GET_BIT_NUMBER(pin)))
#define clear_pin(pin) (GET_PORT_REGISTER(pin) &= ~(1 << GET_BIT_NUMBER(pin)))
#define toggle_pin(pin) (GET_PORT_REGISTER(pin) ^= (1 << GET_BIT_NUMBER(pin)))
#define toggle_pin_pin(pin) (GET_PIN_REGISTER(pin) |= (1 << GET_BIT_NUMBER(pin)))


#endif /* __HAL_GPIO__ */
