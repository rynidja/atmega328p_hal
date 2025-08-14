#ifndef __HAL_GPIO__
#define __HAL_GPIO__

#include <avr/io.h>

#ifndef __AVR_ATmega328P__
#error "MCU Not Implemented!"
#endif


#define DEFINE_PIN(p, n) GPIO_PORT##p, (1 << n)

typedef enum GpioPort {
        GPIO_PORTB = 0,
        GPIO_PORTC,
        GPIO_PORTD
} GpioPort;


typedef enum GpioMode {
        GPIO_INPUT,
        GPIO_INPUT_PULLUP,
        GPIO_OUTPUT
} GpioMode;


static inline volatile uint8_t *_get_port_register(enum GpioPort port) {
        switch (port) {
        case GPIO_PORTB: return &PORTB;
        case GPIO_PORTC: return &PORTC;
        case GPIO_PORTD: return &PORTD;
        default: return 0;
        }
}

static inline volatile uint8_t *_get_ddr_register(enum GpioPort port) {
        switch (port) {
        case GPIO_PORTB: return &DDRB;
        case GPIO_PORTC: return &DDRC;
        case GPIO_PORTD: return &DDRD;
        default: return 0;
        }
}

static inline volatile uint8_t *_get_pin_register(enum GpioPort port) {
        switch (port) {
        case GPIO_PORTB: return &PINB;
        case GPIO_PORTC: return &PINC;
        case GPIO_PORTD: return &PIND;
        default: return 0;
        }
}

static inline void gpio_setup(enum GpioPort gpio_port, uint8_t mask, enum GpioMode gpio_mode) {
        volatile uint8_t *ddr = _get_ddr_register(gpio_port);
        volatile uint8_t *port = _get_port_register(gpio_port);

        switch (gpio_mode) {
        case GPIO_OUTPUT:
                *ddr |= mask;
                break;
        case GPIO_INPUT_PULLUP:
                *port |= mask;
        case GPIO_INPUT:
                *ddr &= ~mask;
                break;
        }
}

static inline void gpio_toggle(enum GpioPort gpio_port, uint8_t mask) {
        volatile uint8_t *pin = _get_pin_register(gpio_port);
        *pin = mask;
}

static inline void gpio_set(enum GpioPort gpio_port, uint8_t mask) {
        volatile uint8_t *port = _get_port_register(gpio_port);
        *port |= mask;
}

static inline void gpio_clear(enum GpioPort gpio_port, uint8_t mask) {
        volatile uint8_t *port = _get_port_register(gpio_port);
        *port &= ~mask;
}

static inline uint8_t gpio_read(enum GpioPort gpio_port, uint8_t mask) {
        volatile uint8_t *pin = _get_pin_register(gpio_port);

        return *pin & mask;
}

static inline void gpio_set_all_pullups() {
        MCUSR &= ~(1 << PUD);
}

#endif /* __HAL_GPIO__ */
