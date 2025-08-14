#ifndef __HAL_TIMER0_H__
#define __HAL_TIMER0_H__

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include <hal/timer.h>

typedef enum {
    TIMER0_MODE_NORMAL = 0,           // WGM02:0 = 0b000
    TIMER0_MODE_PWM_PC,               // Phase Correct PWM, TOP = 0xFF
    TIMER0_MODE_CTC,                  // Clear Timer on Compare Match (OCR0A)
    TIMER0_MODE_FAST_PWM,             // Fast PWM, TOP = 0xFF
    TIMER0_MODE_PWM_PHASE_CORRECT_OCRA, // Phase Correct PWM, TOP = OCR0A
    TIMER0_MODE_FAST_PWM_OCRA        // Fast PWM, TOP = OCR0A
} Timer0Mode;

static inline void timer0_set_mode(Timer0Mode mode) {
    // Clear WGM02, WGM01, WGM00
    TCCR0A &= ~((1 << WGM01) | (1 << WGM00));
    TCCR0B &= ~(1 << WGM02);

    switch (mode) {
        case TIMER0_MODE_NORMAL: // WGM02:0 = 0b000
            break;

        case TIMER0_MODE_PWM_PC: // WGM02:0 = 0b001
            TCCR0A |= (1 << WGM00);
            break;

        case TIMER0_MODE_CTC: // WGM02:0 = 0b010
            TCCR0A |= (1 << WGM01);
            break;

        case TIMER0_MODE_FAST_PWM: // WGM02:0 = 0b011
            TCCR0A |= (1 << WGM01) | (1 << WGM00);
            break;

        case TIMER0_MODE_PWM_PHASE_CORRECT_OCRA: // WGM02:0 = 0b101
            TCCR0A |= (1 << WGM00);
            TCCR0B |= (1 << WGM02);
            break;

        case TIMER0_MODE_FAST_PWM_OCRA: // WGM02:0 = 0b111
            TCCR0A |= (1 << WGM01) | (1 << WGM00);
            TCCR0B |= (1 << WGM02);
            break;

        default:
            break;
    }
}
 

static inline void timer0_set_prescaler(TimerPrescaler prescale) {
        TCCR0B = (TCCR0B & ~0x07) | (uint8_t )prescale;
}

/* Set counter value */
static inline void timer0_set_counter(uint8_t value) {
        TCNT0 = value;
}

/* Get counter value */
static inline uint8_t timer0_get_counter() {
        return TCNT0;
}

/* Set compare register */
static inline void timer0_set_compare_a(uint8_t value) {
        OCR0A = value;
}
static inline void timer0_set_compare_b(uint8_t value) {
        OCR0B = value;
}


#endif /* __HAL_TIMER0_H__ */
