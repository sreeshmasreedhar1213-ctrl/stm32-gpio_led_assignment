#ifndef STM32F401XX_H
#define STM32F401XX_H

#include <stdint.h>

/* ==========================================================================
 * Generic macros
 * ========================================================================== */
#define ENABLE          1
#define DISABLE         0
#define SET             ENABLE
#define RESET           DISABLE
#define GPIO_PIN_SET    SET
#define GPIO_PIN_RESET  RESET

/* ==========================================================================
 * Base addresses of memories
 * ========================================================================== */
#define FLASH_BASEADDR     0x08000000U
#define SRAM1_BASEADDR      0x20000000U

/* ==========================================================================
 * Base addresses of AHBx / APBx bus domains
 * (Every peripheral hangs off one of these buses)
 * ========================================================================== */
#define PERIPH_BASEADDR        0x40000000U
#define APB1PERIPH_BASEADDR    PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR    0x40010000U
#define AHB1PERIPH_BASEADDR    0x40020000U
#define AHB2PERIPH_BASEADDR    0x50000000U

/* ==========================================================================
 * Base addresses of peripherals hanging off AHB1
 * ========================================================================== */
#define GPIOA_BASEADDR     (AHB1PERIPH_BASEADDR + 0x0000)
#define GPIOB_BASEADDR     (AHB1PERIPH_BASEADDR + 0x0400)
#define GPIOC_BASEADDR     (AHB1PERIPH_BASEADDR + 0x0800)
#define GPIOD_BASEADDR     (AHB1PERIPH_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR     (AHB1PERIPH_BASEADDR + 0x1000)
#define GPIOH_BASEADDR     (AHB1PERIPH_BASEADDR + 0x1C00)

#define RCC_BASEADDR       (AHB1PERIPH_BASEADDR + 0x3800)

/* ==========================================================================
 * Register structure for a GPIO port.
 * The order/type of these members MUST match the hardware's register
 * layout exactly (see RM0368, GPIO register map) - the compiler turns
 * "GPIOA->ODR" directly into "read/write 4 bytes at GPIOA_BASEADDR+0x14".
 * ========================================================================== */
typedef struct
{
    uint32_t MODER;     /* 0x00  mode register (input/output/alt-fn/analog) */
    uint32_t OTYPER;    /* 0x04  output type register (push-pull/open-drain) */
    uint32_t OSPEEDR;   /* 0x08  output speed register */
    uint32_t PUPDR;     /* 0x0C  pull-up/pull-down register */
    uint32_t IDR;       /* 0x10  input data register (read pin state here) */
    uint32_t ODR;       /* 0x14  output data register (write pin state here) */
    uint32_t BSRR;      /* 0x18  bit set/reset register (atomic set/clear) */
    uint32_t LCKR;      /* 0x1C  configuration lock register */
    uint32_t AFR[2];    /* 0x20-0x24  AFR[0]=alt-fn low, AFR[1]=alt-fn high */
} GPIO_RegDef_t;

/* ==========================================================================
 * Register structure for RCC (Reset and Clock Control).
 * We mainly use AHB1ENR (turn GPIO port clocks on) and AHB1RSTR (reset a
 * GPIO port). The reserved gaps below exist purely so the later members
 * land at the correct memory offset - we never read/write "RESERVEDx".
 * ========================================================================== */
typedef struct
{
    uint32_t CR;            /* 0x00 */
    uint32_t PLLCFGR;       /* 0x04 */
    uint32_t CFGR;          /* 0x08 */
    uint32_t CIR;           /* 0x0C */
    uint32_t AHB1RSTR;      /* 0x10  used to reset a GPIO port */
    uint32_t AHB2RSTR;      /* 0x14 */
    uint32_t RESERVED0[2];  /* 0x18-0x1C */
    uint32_t APB1RSTR;      /* 0x20 */
    uint32_t APB2RSTR;      /* 0x24 */
    uint32_t RESERVED1[2];  /* 0x28-0x2C */
    uint32_t AHB1ENR;       /* 0x30  used to turn ON a GPIO port's clock */
    uint32_t AHB2ENR;       /* 0x34 */
    uint32_t RESERVED2[2];  /* 0x38-0x3C */
    uint32_t APB1ENR;       /* 0x40 */
    uint32_t APB2ENR;       /* 0x44 */
    uint32_t RESERVED3[2];  /* 0x48-0x4C */
    uint32_t AHB1LPENR;     /* 0x50 */
    uint32_t AHB2LPENR;     /* 0x54 */
    uint32_t RESERVED4[2];  /* 0x58-0x5C */
    uint32_t APB1LPENR;     /* 0x60 */
    uint32_t APB2LPENR;     /* 0x64 */
    uint32_t RESERVED5[2];  /* 0x68-0x6C */
    uint32_t BDCR;          /* 0x70 */
    uint32_t CSR;           /* 0x74 */
    uint32_t RESERVED6[2];  /* 0x78-0x7C */
    uint32_t SSCGR;         /* 0x80 */
    uint32_t PLLI2SCFGR;    /* 0x84 */
    uint32_t DCKCFGR;       /* 0x88 */
} RCC_RegDef_t;

/* ==========================================================================
 * Peripheral definitions: cast each base address to its register-struct
 * type, so "GPIOA->MODER" etc. works in driver code.
 * ========================================================================== */
#define GPIOA   ((GPIO_RegDef_t *)GPIOA_BASEADDR)
#define GPIOB   ((GPIO_RegDef_t *)GPIOB_BASEADDR)
#define GPIOC   ((GPIO_RegDef_t *)GPIOC_BASEADDR)
#define GPIOD   ((GPIO_RegDef_t *)GPIOD_BASEADDR)
#define GPIOE   ((GPIO_RegDef_t *)GPIOE_BASEADDR)
#define GPIOH   ((GPIO_RegDef_t *)GPIOH_BASEADDR)

#define RCC     ((RCC_RegDef_t *)RCC_BASEADDR)

/* ==========================================================================
 * Clock ENABLE macros for GPIO ports (bit positions in RCC->AHB1ENR,
 * see RM0368 section 6.3.10)
 * ========================================================================== */
#define GPIOA_PCLK_EN()   (RCC->AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN()   (RCC->AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN()   (RCC->AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN()   (RCC->AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN()   (RCC->AHB1ENR |= (1 << 4))
#define GPIOH_PCLK_EN()   (RCC->AHB1ENR |= (1 << 7))

/* ==========================================================================
 * Clock DISABLE macros for GPIO ports
 * ========================================================================== */
#define GPIOA_PCLK_DI()   (RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI()   (RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI()   (RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI()   (RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI()   (RCC->AHB1ENR &= ~(1 << 4))
#define GPIOH_PCLK_DI()   (RCC->AHB1ENR &= ~(1 << 7))

/* ==========================================================================
 * Macros to RESET a GPIO port: set its reset bit then immediately clear
 * it again (a quick pulse), returning every register in that port to its
 * power-on default. The do/while(0) is just so the macro behaves like a
 * single statement when you put a semicolon after it.
 * ========================================================================== */
#define GPIOA_REG_RESET()  do { (RCC->AHB1RSTR |= (1 << 0)); (RCC->AHB1RSTR &= ~(1 << 0)); } while(0)
#define GPIOB_REG_RESET()  do { (RCC->AHB1RSTR |= (1 << 1)); (RCC->AHB1RSTR &= ~(1 << 1)); } while(0)
#define GPIOC_REG_RESET()  do { (RCC->AHB1RSTR |= (1 << 2)); (RCC->AHB1RSTR &= ~(1 << 2)); } while(0)
#define GPIOD_REG_RESET()  do { (RCC->AHB1RSTR |= (1 << 3)); (RCC->AHB1RSTR &= ~(1 << 3)); } while(0)
#define GPIOE_REG_RESET()  do { (RCC->AHB1RSTR |= (1 << 4)); (RCC->AHB1RSTR &= ~(1 << 4)); } while(0)
#define GPIOH_REG_RESET()  do { (RCC->AHB1RSTR |= (1 << 7)); (RCC->AHB1RSTR &= ~(1 << 7)); } while(0)

#endif /* STM32F401XX_H */
