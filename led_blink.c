/******************************************************************************
* File Name:   main.c
*
* Description: Register-level (Bare Metal) LED Blinking for PSoC 62.
* Bypasses PDL/BSP to access GPIO registers directly.
*
* Target:      PSoC 6 (Port 11, Pin 1)
*
*******************************************************************************/

/* * cy_device_headers.h is the only necessary include.
 * It provides the struct definitions for registers (e.g., GPIO_PRT_Type)
 * and their base addresses.
 */
#include "cy_device_headers.h"

/*******************************************************************************
* Macros
*******************************************************************************/
/* The example uses Port 11, Pin 1 */
#define LED_PORT_IDX        (11UL)
#define LED_PIN_IDX         (1UL)

/* Pointer to the specific Port 11 Register Structure */
#define LED_PORT            GPIO_PRT11

/* * Drive Mode: Strong Drive
 * value '6' is standard Strong Drive for PSoC GPIOs
 */
#define CY_GPIO_DM_STRONG   (0x06UL)

/* Approximate loop count for delay (depends on CPU clock frequency) */
#define DELAY_COUNT         (2000000UL)

/*******************************************************************************
* Function Name: main
*******************************************************************************/
int main(void)
{
    /* * NOTE: SystemInit() is automatically called by the startup assembly
     * code before main(). It sets up the vector table and basic clocks.
     */

    /* =========================================================================
     * 1. GPIO Configuration (Direct Register Write)
     * ========================================================================= */

    /* * Configure the Drive Mode to "Strong Drive" (Output).
     * The CFG register has 4 bits per pin.
     * We must shift the mode value (6) to the position of Pin 1 (bits 4-7).
     *
     * Formula: ~(Mask) & Old | (Mode << (Pin * 4))
     */
    uint32_t pinCfg = LED_PORT->CFG; // Read current state

    // Clear the 4 bits belonging to Pin 1
    pinCfg &= ~(0xFUL << (LED_PIN_IDX * 4));

    // Set the 4 bits to Strong Drive (0x6)
    pinCfg |= (CY_GPIO_DM_STRONG << (LED_PIN_IDX * 4));

    // Write back to register
    LED_PORT->CFG = pinCfg;


    /* =========================================================================
     * 2. Main Loop
     * ========================================================================= */
    for (;;)
    {
        /* * TOGGLE:
         * PSoC 6 GPIO ports have a dedicated "INV" (Invert) register.
         * Writing a '1' to the bit corresponding to the pin toggles it atomically.
         * This avoids Read-Modify-Write operations.
         */
    	/* Toggle bit using XOR on the OUT register */
    	LED_PORT->OUT ^= (1UL << LED_PIN_IDX);

        /* * DELAY:
         * Simple software delay loop.
         * 'volatile' prevents the compiler from optimizing this loop away.
         */
        volatile uint32_t delayCounter = 0;
        for(delayCounter = 0; delayCounter < DELAY_COUNT; delayCounter++)
        {
            /* No operation, just burn cycles */
            __NOP();
        }
    }
}
