/* ==========================================================================
 * stm32f401xx_gpio_driver.h
 * --------------------------------------------------------------------------
 * Public API for the GPIO driver. main.c includes ONLY this file (which
 * itself includes stm32f401xx.h) and never touches any register directly.
 * ========================================================================== */

#ifndef STM32F401XX_GPIO_DRIVER_H
#define STM32F401XX_GPIO_DRIVER_H

#include "stm32f401xx.h"

/* ==========================================================================
 * GPIO_PinConfig_t - settings for ONE pin, filled in by the application
 * before calling GPIO_Init().
 * ========================================================================== */
typedef struct
{
    uint8_t GPIO_PinNumber;        /* one of GPIO_PIN_NO_0 .. GPIO_PIN_NO_15 */
    uint8_t GPIO_PinMode;          /* one of GPIO_MODE_xxx                   */
    uint8_t GPIO_PinSpeed;         /* one of GPIO_SPEED_xxx                  */
    uint8_t GPIO_PinPuPdControl;   /* one of GPIO_NO_PUPD / GPIO_PIN_PU/PD   */
    uint8_t GPIO_PinOPType;        /* one of GPIO_OP_TYPE_PP / OD            */
    uint8_t GPIO_PinAltFunMode;    /* only used if mode == GPIO_MODE_ALTFN   */
} GPIO_PinConfig_t;

/* ==========================================================================
 * GPIO_Handle_t - which port, and the pin's desired configuration.
 * You build one of these in main.c and pass its address to GPIO_Init().
 * ========================================================================== */
typedef struct
{
    GPIO_RegDef_t   *pGPIOx;          /* e.g. GPIOA, GPIOC ...               */
    GPIO_PinConfig_t GPIO_PinConfig;  /* the pin settings above              */
} GPIO_Handle_t;

/* ==========================================================================
 * @GPIO_PIN_NUMBERS - which pin (0-15) on the port
 * ========================================================================== */
#define GPIO_PIN_NO_0    0
#define GPIO_PIN_NO_1    1
#define GPIO_PIN_NO_2    2
#define GPIO_PIN_NO_3    3
#define GPIO_PIN_NO_4    4
#define GPIO_PIN_NO_5    5
#define GPIO_PIN_NO_6    6
#define GPIO_PIN_NO_7    7
#define GPIO_PIN_NO_8    8
#define GPIO_PIN_NO_9    9
#define GPIO_PIN_NO_10   10
#define GPIO_PIN_NO_11   11
#define GPIO_PIN_NO_12   12
#define GPIO_PIN_NO_13   13
#define GPIO_PIN_NO_14   14
#define GPIO_PIN_NO_15   15

/* ==========================================================================
 * @GPIO_PIN_MODES - values for GPIO_PinMode
 * (matches the 2-bit encoding of the MODER register)
 * ========================================================================== */
#define GPIO_MODE_IN        0
#define GPIO_MODE_OUT       1
#define GPIO_MODE_ALTFN     2
#define GPIO_MODE_ANALOG    3

/* ==========================================================================
 * @GPIO_PIN_OUTPUT_TYPES - values for GPIO_PinOPType
 * ========================================================================== */
#define GPIO_OP_TYPE_PP   0   /* push-pull   (use this for LEDs)  */
#define GPIO_OP_TYPE_OD   1   /* open-drain                       */

/* ==========================================================================
 * @GPIO_PIN_SPEEDS - values for GPIO_PinSpeed
 * ========================================================================== */
#define GPIO_SPEED_LOW       0
#define GPIO_SPEED_MEDIUM    1
#define GPIO_SPEED_FAST      2
#define GPIO_SPEED_HIGH      3

/* ==========================================================================
 * @GPIO_PIN_PUPD - values for GPIO_PinPuPdControl
 * ========================================================================== */
#define GPIO_NO_PUPD   0
#define GPIO_PIN_PU    1
#define GPIO_PIN_PD    2

/* ==========================================================================
 * API supported by this driver
 * ========================================================================== */

/* Peripheral clock setup - call this BEFORE GPIO_Init() for any port you use */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnOrDi);

/* Init / De-init */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

/* Read */
uint8_t  GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);

/* Write */
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);

#endif /* STM32F401XX_GPIO_DRIVER_H */
