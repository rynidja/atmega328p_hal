#ifndef __HAL_EXTI__
#define __HAL_EXTI__

#ifndef __AVR_ATmega328P__
#error "MCU Not Implemented!"
#endif

#include <stdint.h>
#include <avr/interrupt.h>

/**
 * @file exti.h
 * @brief External Interrupt (EXTI) HAL 
 *
 * Provides configuration, enabling, and flag handling for external interrupts.
 */


#define EXTI0  (1 << INT0)       /**< INT0 */
#define EXTI1  (1 << INT1)      /**< INT1 */


/**
 * @enum ExtiTrigger
 * @brief Trigger modes for external interrupts.
 */
typedef enum ExtiTrigger {
        TRIGGER_LOW         = 0b00, /**< Trigger on low level */
        TRIGGER_CHANGE      = 0b01, /**< Trigger on logical change*/
        TRIGGER_FALLING     = 0b10, /**< Trigger on falling edge*/
        TRIGGER_RISING      = 0b11  /**< Trigger on rising edge*/
} ExtiTrigger;



static inline uint8_t _exti_get_isc(uint8_t exti) {
        switch (exti) {
        case EXTI0: return ISC00;
        case EXTI1: return ISC10;
        default: return 0;
        }
}

static inline void _exti_write_mode_bits(uint8_t exti, enum ExtiTrigger trigger, uint8_t *eicra) {
        uint8_t isc = _exti_get_isc(exti);

        *eicra &= ~(3 << isc);
        *eicra |= ((uint8_t) trigger << isc);
}

/**
 * @brief Configure external interrupt trigger. 
 *
 * @param extis External interrupt (EXTI0, EXTI1, EXTI0 | EXTI1).
 * @param trigger Trigger mode (see @ref ExtiTrigger).
 *
 * Sets the external interrupt trigger mode. 
 * Does not enable the interrupt; call exti_enable() separately.
 */
static inline void exti_setup(uint8_t extis, enum ExtiTrigger trigger) {
        uint8_t tmp = (uint8_t) EICRA;

        if (extis & EXTI0) _exti_write_mode_bits(EXTI0, trigger, &tmp);
        if (extis & EXTI1) _exti_write_mode_bits(EXTI1, trigger, &tmp);

        EICRA = tmp;
}

/**
 * @brief Enable the external interrupt.
 *
 * @param extis External interrupt (EXTI0, EXTI1, EXTI0 | EXTI1).
 */
static inline void exti_enable(uint8_t extis) {
        EIMSK |= extis;
}

/**
 * @brief Disable the external interrupt.
 *
 * @param extis External interrupt (EXTI0, EXTI1, EXTI0 | EXTI1).
 */
static inline void exti_disable(uint8_t extis) {
        EIMSK &= ~extis;
}

/**
 * @brief Clear the interrupt flag for the specified external interrupts.
 *
 * @param extis External interrupt (EXTI0, EXTI1, EXTI0 | EXTI1).
 *
 * This writes a logic '1' to the corresponding bits in EIFR to clear theme.
 */
static inline void exti_clear_flag(uint8_t extis) {
        EIFR = extis;  // writing `1` to INTFn clears it and '0' doesn't change it
}

/**
 * @brief Get the status of the interrupt flag.
 *
 * @param exti External interrupt (EXTI0, EXTI1).
 * @return Nonzero if the interrupt flag is set; 0 otherwise.
 */
static inline uint8_t exti_get_flag(uint8_t exti){
        return (EIFR & exti);
}

#endif /* __HAL_EXTI__ */
