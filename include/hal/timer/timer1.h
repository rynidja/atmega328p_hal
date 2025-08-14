#ifndef __HAL_TIMER1__
#define __HAL_TIMER1__

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include <hal/timer.h>

typedef enum {
        TIMER1_MODE_NORMAL = 0,                  // 0: TOP = 0xFFFF
        TIMER1_MODE_PWM_PC_8BIT,                 // 1: Phase Correct PWM, 8-bit
        TIMER1_MODE_PWM_PC_9BIT,                 // 2: Phase Correct PWM, 9-bit
        TIMER1_MODE_PWM_PC_10BIT,                // 3: Phase Correct PWM, 10-bit
        TIMER1_MODE_CTC_OCR1A,                   // 4: CTC with OCR1A as TOP
        TIMER1_MODE_FAST_PWM_8BIT,               // 5: Fast PWM, 8-bit
        TIMER1_MODE_FAST_PWM_9BIT,               // 6: Fast PWM, 9-bit
        TIMER1_MODE_FAST_PWM_10BIT,              // 7: Fast PWM, 10-bit
        TIMER1_MODE_PWM_PF_ICR1,                 // 8: Phase & Frequency Correct PWM, TOP = ICR1
        TIMER1_MODE_PWM_PF_OCR1A,                // 9: Phase & Frequency Correct PWM, TOP = OCR1A
        TIMER1_MODE_PWM_PC_ICR1,                 // 10: Phase Correct PWM, TOP = ICR1
        TIMER1_MODE_PWM_PC_OCR1A,                // 11: Phase Correct PWM, TOP = OCR1A
        TIMER1_MODE_CTC_ICR1,                    // 12: CTC with ICR1 as TOP
        TIMER1_MODE_FAST_PWM_ICR1,               // 14: Fast PWM, TOP = ICR1
        TIMER1_MODE_FAST_PWM_OCR1A               // 15: Fast PWM, TOP = OCR1A
} Timer1Mode;


static inline void timer1_set_mode(Timer1Mode mode) {
        // Clear WGM bits
        TCCR1A &= ~((1 << WGM10) | (1 << WGM11));
        TCCR1B &= ~((1 << WGM12) | (1 << WGM13));

        switch (mode) {
        case TIMER1_MODE_NORMAL:                          // WGM13:0 = 0b0000
                break;

        case TIMER1_MODE_PWM_PC_8BIT:                     // WGM13:0 = 0b0001
                TCCR1A |= (1 << WGM10);
                break;

        case TIMER1_MODE_PWM_PC_9BIT:                     // WGM13:0 = 0b0010
                TCCR1A |= (1 << WGM11);
                break;

        case TIMER1_MODE_PWM_PC_10BIT:                    // WGM13:0 = 0b0011
                TCCR1A |= (1 << WGM10) | (1 << WGM11);
                break;

        case TIMER1_MODE_CTC_OCR1A:                       // WGM13:0 = 0b0100
                TCCR1B |= (1 << WGM12);
                break;

        case TIMER1_MODE_FAST_PWM_8BIT:                   // WGM13:0 = 0b0101
                TCCR1A |= (1 << WGM10);
                TCCR1B |= (1 << WGM12);
                break;

        case TIMER1_MODE_FAST_PWM_9BIT:                   // WGM13:0 = 0b0110
                TCCR1A |= (1 << WGM11);
                TCCR1B |= (1 << WGM12);
                break;

        case TIMER1_MODE_FAST_PWM_10BIT:                  // WGM13:0 = 0b0111
                TCCR1A |= (1 << WGM10) | (1 << WGM11);
                TCCR1B |= (1 << WGM12);
                break;

        case TIMER1_MODE_PWM_PF_ICR1:                     // WGM13:0 = 0b1000
                TCCR1B |= (1 << WGM13);
                break;

        case TIMER1_MODE_PWM_PF_OCR1A:                    // WGM13:0 = 0b1001
                TCCR1A |= (1 << WGM10);
                TCCR1B |= (1 << WGM13);
                break;

        case TIMER1_MODE_PWM_PC_ICR1:                     // WGM13:0 = 0b1010
                TCCR1A |= (1 << WGM11);
                TCCR1B |= (1 << WGM13);
                break;

        case TIMER1_MODE_PWM_PC_OCR1A:                    // WGM13:0 = 0b1011
                TCCR1A |= (1 << WGM10) | (1 << WGM11);
                TCCR1B |= (1 << WGM13);
                break;

        case TIMER1_MODE_CTC_ICR1:                        // WGM13:0 = 0b1100
                TCCR1B |= (1 << WGM12) | (1 << WGM13);
                break;

        case TIMER1_MODE_FAST_PWM_ICR1:                   // WGM13:0 = 0b1110
                TCCR1A |= (1 << WGM11);
                TCCR1B |= (1 << WGM12) | (1 << WGM13);
                break;

        case TIMER1_MODE_FAST_PWM_OCR1A:                  // WGM13:0 = 0b1111
                TCCR1A |= (1 << WGM10) | (1 << WGM11);
                TCCR1B |= (1 << WGM12) | (1 << WGM13);
                break;
        }
}

typedef enum {
    TIMER1_IC_EDGE_FALLING = 0,
    TIMER1_IC_EDGE_RISING = 1
} Timer1ICEdge;


static inline void timer1_setup_ic(uint8_t noise_canceler, Timer1ICEdge edge) {
    if (noise_canceler) {
        TCCR1B |= (1 << ICNC1);  // Enable Noise Canceler
    } else {
        TCCR1B &= ~(1 << ICNC1); // Disable Noise Canceler
    }

    if (edge == TIMER1_IC_EDGE_RISING) {
        TCCR1B |= (1 << ICES1);  // Capture on Rising Edge
    } else {
        TCCR1B &= ~(1 << ICES1); // Capture on Falling Edge
    }
}


static inline void timer1_set_prescaler(TimerPrescaler prescale) {
        TCCR1B = (TCCR1B & ~0x07) | (uint8_t )prescale;
}
/**
 * Set the current counter value of Timer1.
 * @param value The 16-bit value to load into TCNT1.
 */
static inline void timer1_set_counter(uint16_t value) {
    TCNT1 = value;
}

/**
 * Get the current counter value of Timer1.
 * @return The 16-bit current value of TCNT1.
 */
static inline uint16_t timer1_get_counter(void) {
    return TCNT1;
}


/**
 * Set the compare value for channel A of Timer1 (OCR1A).
 * @param value The 16-bit compare match value.
 */
static inline void timer1_set_compare_a(uint16_t value) {
    OCR1A = value;
}

/**
 * Set the compare value for channel B of Timer1 (OCR1B).
 * @param value The 16-bit compare match value.
 */
static inline void timer1_set_compare_b(uint16_t value) {
    OCR1B = value;
}

// If using modes where TOP is ICR1
static inline void timer1_set_top(uint16_t value) {
    ICR1 = value;
}


#endif /* __HAL_TIMER1__ */
