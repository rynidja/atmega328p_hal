#ifndef __HAL_TIMER__
#define __HAL_TIMER__

#ifndef __AVR_ATmega328P__
#error "MCU Not Implemented!"
#endif

#include <avr/io.h>
#include <stdint.h>

/** @file timer.h
 *  @brief Hardware Abstraction Layer (HAL) for AVR Timers on ATmega328P.
 */

/** @brief Timer identifiers */
typedef enum Timer {
    TIMER0,
    TIMER1,
    TIMER2
} Timer;

/** @brief Timer Compare Output Channels */
typedef enum TimerOutputCompare {
    TIMER_COMPARE_A,
    TIMER_COMPARE_B
} TimerOutputCompare;

/** @brief Compare Output Modes for OCxA/OCxB pins */
typedef enum TimerOutputCompareMode {
    TIMER_OUTPUT_DISCONNECTED = 0,  /**< OCx disconnected */
    TIMER_OUTPUT_TOGGLE       = 1,  /**< Toggle OCx on match (only in non-PWM modes) */
    TIMER_OUTPUT_CLEAR        = 2,  /**< Clear OCx on match */
    TIMER_OUTPUT_SET          = 3   /**< Set OCx on match */
} TimerOutputCompareMode;

/** @brief Timer prescaler and external clock sources */
typedef enum {
    TIMER_STOP          = 0,  /**< No clock source (timer stopped) */
    TIMER_PRESCALE_1    = 1,  /**< clk/1 */
    TIMER_PRESCALE_8    = 2,  /**< clk/8 */
    TIMER_PRESCALE_64   = 3,  /**< clk/64 */
    TIMER_PRESCALE_256  = 4,  /**< clk/256 */
    TIMER_PRESCALE_1024 = 5,  /**< clk/1024 */
    TIMER_EXT_FALLING   = 6,  /**< External clock source on Tn pin, falling edge */
    TIMER_EXT_RISING    = 7   /**< External clock source on Tn pin, rising edge */
} TimerPrescaler;

typedef enum {
    TIMER2_STOP          = 0,
    TIMER2_PRESCALE_1    = 1,
    TIMER2_PRESCALE_8    = 2,
    TIMER2_PRESCALE_32   = 3,
    TIMER2_PRESCALE_64   = 4,
    TIMER2_PRESCALE_128  = 5,
    TIMER2_PRESCALE_256  = 6,
    TIMER2_PRESCALE_1024 = 7
} Timer2Prescaler;

/** @brief Timer interrupt masks */
#define TIMER_OVERFLOW_IRQ     1   /**< Overflow interrupt */
#define TIMER_COMPARE_A_IRQ    2   /**< Compare Match A interrupt */
#define TIMER_COMPARE_B_IRQ    4   /**< Compare Match B interrupt */
#define TIMER_ICF_IRQ          32  /**< Input Capture Flag (only Timer1) */

/** @brief Stop the timer by clearing prescaler bits */
static inline void timer_stop(Timer timer) {
    switch (timer) {
        case TIMER0: TCCR0B &= ~0x07; break;
        case TIMER1: TCCR1B &= ~0x07; break;
        case TIMER2: TCCR2B &= ~0x07; break;
    }
}

/** @brief Enable selected timer interrupts */
static inline void timer_enable_irq(Timer timer, uint8_t irqs) {
    volatile uint8_t* mask_register = _timer_get_mask_register(timer);
    *mask_register |= irqs;
}

/** @brief Disable selected timer interrupts */
static inline void timer_disable_irq(Timer timer, uint8_t irqs) {
    volatile uint8_t* mask_register = _timer_get_mask_register(timer);
    *mask_register &= ~irqs;
}

/** @brief Check if a timer interrupt flag is set */
static inline uint8_t timer_get_flag(Timer timer, uint8_t irq) {
    volatile uint8_t* flag_register = _timer_get_flag_register(timer);
    return *flag_register & irq;
}

/** @brief Clear a specific timer interrupt flag */
static inline void timer_clear_flag(Timer timer, uint8_t irq) {
    volatile uint8_t* flag_register = _timer_get_flag_register(timer);
    *flag_register &= ~irq;
}

/** @brief Set the compare output behavior (COMnA/Bx1:0) */
static inline void timer_set_oc_mode(Timer timer, TimerOutputCompare oc, TimerOutputCompareMode mode) {
    volatile uint8_t* tccrX;
    uint8_t comx0;

    switch (oc) {
        case TIMER_COMPARE_A:
            tccrX = (volatile uint8_t*)&_timer_get_tccrA(timer);
            comx0 = _timer_get_comA0(timer);
            break;
        case TIMER_COMPARE_B:
            tccrX = (volatile uint8_t*)&_timer_get_tccrB(timer);
            comx0 = _timer_get_comB0(timer);
            break;
        default:
            return;
    }

    uint8_t tmp = *tccrX;
    tmp &= ~(0x03 << comx0);             // Clear COMx1:0 bits
    tmp |= ((uint8_t)mode << comx0);     // Set new mode
    *tccrX = tmp;
}

/** @internal @brief Get TCCRxA register reference */
static inline volatile uint8_t _timer_get_tccrA(Timer timer) {
    switch (timer) {
        case TIMER0: return TCCR0A;
        case TIMER1: return TCCR1A;
        case TIMER2: return TCCR2A;
        default: return 0;
    }
}

/** @internal @brief Get TCCRxB register reference */
static inline volatile uint8_t _timer_get_tccrB(Timer timer) {
    switch (timer) {
        case TIMER0: return TCCR0B;
        case TIMER1: return TCCR1B;
        case TIMER2: return TCCR2B;
        default: return 0;
    }
}

/** @internal @brief Get COMnx0 bit offset for channel A */
static inline uint8_t _timer_get_comA0(Timer timer) {
    switch (timer) {
        case TIMER0: return COM0A0;
        case TIMER1: return COM1A0;
        case TIMER2: return COM2A0;
        default: return 0;
    }
}

/** @internal @brief Get COMnx0 bit offset for channel B */
static inline uint8_t _timer_get_comB0(Timer timer) {
    switch (timer) {
        case TIMER0: return COM0B0;
        case TIMER1: return COM1B0;
        case TIMER2: return COM2B0;
        default: return 0;
    }
}

/** @internal @brief Get interrupt mask register pointer */
static inline volatile uint8_t* _timer_get_mask_register(Timer timer) {
    switch (timer) {
        case TIMER0: return &TIMSK0;
        case TIMER1: return &TIMSK1;
        case TIMER2: return &TIMSK2;
        default: return 0;
    }
}

/** @internal @brief Get interrupt flag register pointer */
static inline volatile uint8_t* _timer_get_flag_register(Timer timer) {
    switch (timer) {
        case TIMER0: return &TIFR0;
        case TIMER1: return &TIFR1;
        case TIMER2: return &TIFR2;
        default: return 0;
    }
}

#endif /* __HAL_TIMER__ */
