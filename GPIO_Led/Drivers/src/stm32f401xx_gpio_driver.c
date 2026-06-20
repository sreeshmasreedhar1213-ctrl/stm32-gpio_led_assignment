/* ==========================================================================
 * stm32f401xx_gpio_driver.c
 * --------------------------------------------------------------------------
 * Implementation of the GPIO driver declared in stm32f401xx_gpio_driver.h.
 * This is the ONLY file that directly manipulates GPIO/RCC registers.
 * ========================================================================== */

#include "stm32f401xx_gpio_driver.h"

/* --------------------------------------------------------------------------
 * GPIO_PeriClockControl()
 * Turns the AHB1 bus clock for the given GPIO port ON or OFF.
 * A peripheral's registers cannot be configured until its clock is enabled -
 * that's why this must be called before GPIO_Init().
 * -------------------------------------------------------------------------- */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnOrDi)
{
    if (EnOrDi == ENABLE)
    {
        if (pGPIOx == GPIOA)      { GPIOA_PCLK_EN(); }
        else if (pGPIOx == GPIOB) { GPIOB_PCLK_EN(); }
        else if (pGPIOx == GPIOC) { GPIOC_PCLK_EN(); }
        else if (pGPIOx == GPIOD) { GPIOD_PCLK_EN(); }
        else if (pGPIOx == GPIOE) { GPIOE_PCLK_EN(); }
        else if (pGPIOx == GPIOH) { GPIOH_PCLK_EN(); }
    }
    else
    {
        if (pGPIOx == GPIOA)      { GPIOA_PCLK_DI(); }
        else if (pGPIOx == GPIOB) { GPIOB_PCLK_DI(); }
        else if (pGPIOx == GPIOC) { GPIOC_PCLK_DI(); }
        else if (pGPIOx == GPIOD) { GPIOD_PCLK_DI(); }
        else if (pGPIOx == GPIOE) { GPIOE_PCLK_DI(); }
        else if (pGPIOx == GPIOH) { GPIOH_PCLK_DI(); }
    }
}

/* --------------------------------------------------------------------------
 * GPIO_Init()
 * Configures ONE pin (mode, speed, pull-up/down, output type, alt-fn)
 * according to the settings the caller placed in pGPIOHandle->GPIO_PinConfig.
 *
 * Every GPIO register packs 16 pins into one 32-bit register, 2 (or 1, or 4)
 * bits per pin. The pattern is always the same:
 *   1) clear the bits belonging to this pin (AND with ~mask)
 *   2) OR in the new value, shifted into position for this pin
 * -------------------------------------------------------------------------- */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
    uint32_t temp = 0;
    uint8_t  pin  = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber;

    /* ---- 1) MODE: 2 bits per pin in MODER (Input/Output/AltFn/Analog) ---- */
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pin));
    pGPIOHandle->pGPIOx->MODER &= ~(0x3 << (2 * pin));   /* clear old value */
    pGPIOHandle->pGPIOx->MODER |= temp;                  /* set new value   */

    /* ---- 2) SPEED: 2 bits per pin in OSPEEDR ---- */
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (2 * pin));
    pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3 << (2 * pin));
    pGPIOHandle->pGPIOx->OSPEEDR |= temp;

    /* ---- 3) PULL-UP / PULL-DOWN: 2 bits per pin in PUPDR ---- */
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << (2 * pin));
    pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 << (2 * pin));
    pGPIOHandle->pGPIOx->PUPDR |= temp;

    /* ---- 4) OUTPUT TYPE: 1 bit per pin in OTYPER (push-pull/open-drain) ----
     * Only meaningful for output pins, but harmless to set for input pins. */
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType << pin);
    pGPIOHandle->pGPIOx->OTYPER &= ~(0x1 << pin);
    pGPIOHandle->pGPIOx->OTYPER |= temp;

    /* ---- 5) ALTERNATE FUNCTION: 4 bits per pin, split across AFR[0]/AFR[1] ----
     * Not used by this assignment (no UART/SPI/I2C pins), but included for
     * completeness so the driver works if you ever need an alt-fn pin. */
    if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN)
    {
        uint8_t afrIndex   = pin / 8;   /* 0 = AFRL (pins 0-7), 1 = AFRH (pins 8-15) */
        uint8_t afrPos     = pin % 8;

        pGPIOHandle->pGPIOx->AFR[afrIndex] &= ~(0xF << (4 * afrPos));
        pGPIOHandle->pGPIOx->AFR[afrIndex] |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * afrPos));
    }
}

/* --------------------------------------------------------------------------
 * GPIO_DeInit()
 * Returns every register of the given port back to its power-on-reset
 * value, using the reset macros defined in stm32f401xx.h.
 * -------------------------------------------------------------------------- */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
    if (pGPIOx == GPIOA)      { GPIOA_REG_RESET(); }
    else if (pGPIOx == GPIOB) { GPIOB_REG_RESET(); }
    else if (pGPIOx == GPIOC) { GPIOC_REG_RESET(); }
    else if (pGPIOx == GPIOD) { GPIOD_REG_RESET(); }
    else if (pGPIOx == GPIOE) { GPIOE_REG_RESET(); }
    else if (pGPIOx == GPIOH) { GPIOH_REG_RESET(); }
}

/* --------------------------------------------------------------------------
 * GPIO_ReadFromInputPin()
 * Reads the IDR (Input Data Register), shifts the bit for this pin down to
 * bit 0, and masks off everything else -> returns 0 or 1.
 * -------------------------------------------------------------------------- */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
    uint8_t value = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x00000001);
    return value;
}

/* --------------------------------------------------------------------------
 * GPIO_ReadFromInputPort()
 * Reads all 16 pins of the port at once (rarely needed, included for
 * completeness).
 * -------------------------------------------------------------------------- */
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
    return (uint16_t)pGPIOx->IDR;
}

/* --------------------------------------------------------------------------
 * GPIO_WriteToOutputPin()
 * Sets or clears a single bit in ODR (Output Data Register), leaving every
 * other pin in that port untouched.
 * -------------------------------------------------------------------------- */
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value)
{
    if (Value == GPIO_PIN_SET)
    {
        pGPIOx->ODR |= (1 << PinNumber);
    }
    else
    {
        pGPIOx->ODR &= ~(1 << PinNumber);
    }
}

/* --------------------------------------------------------------------------
 * GPIO_WriteToOutputPort()
 * Writes all 16 pins of the port at once (included for completeness).
 * -------------------------------------------------------------------------- */
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value)
{
    pGPIOx->ODR = Value;
}

/* --------------------------------------------------------------------------
 * GPIO_ToggleOutputPin()
 * Flips a single output pin: XOR-ing a bit with 1 turns a 0 into a 1 and
 * a 1 into a 0, which is exactly "toggle".
 * -------------------------------------------------------------------------- */
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
    pGPIOx->ODR ^= (1 << PinNumber);
}
