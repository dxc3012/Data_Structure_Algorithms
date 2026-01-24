/*
 * =============================================================================
 *                    BAI 13: MEMORY-MAPPED I/O
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu khai niem Memory-Mapped I/O
 * - Biet cach truy cap thanh ghi phan cung bang con tro
 * - Viet macro va ham truy cap thanh ghi
 * - Ung dung thuc te: GPIO, UART, Timer...
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdint.h>

/*
 * =============================================================================
 * PHAN 1: MEMORY-MAPPED I/O LA GI?
 * =============================================================================
 *
 * Trong he thong nhung (Embedded):
 * - Cac thiet bi ngoai vi (peripheral) co cac THANH GHI (register)
 * - Moi thanh ghi co mot DIA CHI CO DINH trong bo nho
 * - CPU doc/ghi vao cac dia chi nay de dieu khien thiet bi
 *
 * Memory Map (ban do bo nho) - vi du STM32:
 *
 *    0x00000000 - 0x1FFFFFFF : Flash memory (code)
 *    0x20000000 - 0x3FFFFFFF : SRAM (data)
 *    0x40000000 - 0x5FFFFFFF : Peripherals (GPIO, UART, SPI...)
 *    0xE0000000 - 0xFFFFFFFF : System (NVIC, SysTick...)
 *
 * Vi du:
 *    GPIO Port A Data Register o dia chi 0x40020014
 *    De bat LED, ghi gia tri vao dia chi nay
 *
 * =============================================================================
 */


/*
 * =============================================================================
 * PHAN 2: TRUY CAP THANH GHI BANG CON TRO
 * =============================================================================
 *
 * Cu phap:
 *    *(volatile uint32_t*)0x40020014 = 0x01;  // Ghi
 *    uint32_t val = *(volatile uint32_t*)0x40020014;  // Doc
 *
 * Giai thich:
 *    (volatile uint32_t*)0x40020014  : Ep dia chi thanh con tro
 *    *(...)                           : Dereference de doc/ghi
 *    volatile                         : Bat buoc doc/ghi thuc su
 *
 * =============================================================================
 */


/* Mo phong thanh ghi (trong thuc te, day la dia chi that) */
static uint32_t fake_gpio_moder = 0;
static uint32_t fake_gpio_odr = 0;
static uint32_t fake_gpio_idr = 0x00000005;     /* Gia lap input */


void demo_direct_register_access() {
    printf("\n=== TRUY CAP THANH GHI TRUC TIEP ===\n");

    /* Lay dia chi cua bien gia lap (trong thuc te la dia chi co dinh) */
    volatile uint32_t *GPIOA_MODER = &fake_gpio_moder;
    volatile uint32_t *GPIOA_ODR = &fake_gpio_odr;
    volatile uint32_t *GPIOA_IDR = &fake_gpio_idr;

    printf("Dia chi GPIOA_MODER: %p\n", (void*)GPIOA_MODER);
    printf("Dia chi GPIOA_ODR:   %p\n", (void*)GPIOA_ODR);
    printf("Dia chi GPIOA_IDR:   %p\n", (void*)GPIOA_IDR);

    /* Ghi vao thanh ghi */
    *GPIOA_MODER = 0x00000001;      /* Cau hinh pin 0 la output */
    *GPIOA_ODR = 0x00000001;        /* Bat pin 0 */

    printf("\nSau khi ghi:\n");
    printf("  GPIOA_MODER = 0x%08X\n", *GPIOA_MODER);
    printf("  GPIOA_ODR   = 0x%08X\n", *GPIOA_ODR);

    /* Doc tu thanh ghi */
    uint32_t input = *GPIOA_IDR;
    printf("  GPIOA_IDR   = 0x%08X (input)\n", input);
}


/*
 * =============================================================================
 * PHAN 3: DINH NGHIA DIA CHI BANG MACRO
 * =============================================================================
 *
 * Trong thuc te, cac dia chi duoc dinh nghia trong header file
 *
 * =============================================================================
 */


/* Dinh nghia dia chi co so (gia lap) */
#define PERIPH_BASE         ((uint32_t)0x40000000)
#define AHB1_BASE           (PERIPH_BASE + 0x00020000)
#define GPIOA_BASE          (AHB1_BASE + 0x0000)
#define GPIOB_BASE          (AHB1_BASE + 0x0400)

/* Offset cac thanh ghi trong GPIO */
#define GPIO_MODER_OFFSET   0x00
#define GPIO_OTYPER_OFFSET  0x04
#define GPIO_OSPEEDR_OFFSET 0x08
#define GPIO_PUPDR_OFFSET   0x0C
#define GPIO_IDR_OFFSET     0x10
#define GPIO_ODR_OFFSET     0x14
#define GPIO_BSRR_OFFSET    0x18


/* Macro truy cap thanh ghi (CACH DUNG TRONG THUC TE) */
/* Chu y: Day la gia lap, trong thuc te dung dia chi that */
#define GPIOA_MODER_ADDR    (&fake_gpio_moder)
#define GPIOA_ODR_ADDR      (&fake_gpio_odr)
#define GPIOA_IDR_ADDR      (&fake_gpio_idr)

/* Cach dung trong thuc te:
 * #define GPIOA_MODER    (*(volatile uint32_t*)(GPIOA_BASE + GPIO_MODER_OFFSET))
 * #define GPIOA_ODR      (*(volatile uint32_t*)(GPIOA_BASE + GPIO_ODR_OFFSET))
 */


void demo_macro_register() {
    printf("\n=== DINH NGHIA THANH GHI BANG MACRO ===\n\n");

    printf("Cach dinh nghia trong thuc te:\n");
    printf("  #define PERIPH_BASE    0x40000000\n");
    printf("  #define GPIOA_BASE     (PERIPH_BASE + 0x00020000)\n");
    printf("  #define GPIOA_ODR      (*(volatile uint32_t*)(GPIOA_BASE + 0x14))\n\n");

    printf("Su dung:\n");
    printf("  GPIOA_ODR = 0x01;     // Ghi\n");
    printf("  val = GPIOA_ODR;      // Doc\n");
}


/*
 * =============================================================================
 * PHAN 4: STRUCT OVERLAY
 * =============================================================================
 *
 * Cach hien dai: Dinh nghia struct cho tat ca thanh ghi
 * Sau do dat con tro tro toi dia chi co so
 *
 * Uu diem:
 * - Code ro rang, de doc
 * - IDE ho tro autocomplete
 * - De bao tri
 *
 * =============================================================================
 */


/* Dinh nghia struct cho GPIO */
typedef struct {
    volatile uint32_t MODER;    /* Mode register */
    volatile uint32_t OTYPER;   /* Output type */
    volatile uint32_t OSPEEDR;  /* Output speed */
    volatile uint32_t PUPDR;    /* Pull-up/pull-down */
    volatile uint32_t IDR;      /* Input data */
    volatile uint32_t ODR;      /* Output data */
    volatile uint32_t BSRR;     /* Bit set/reset */
    volatile uint32_t LCKR;     /* Lock */
    volatile uint32_t AFRL;     /* Alternate function low */
    volatile uint32_t AFRH;     /* Alternate function high */
} GPIO_TypeDef;


/* Mo phong instance */
static GPIO_TypeDef gpio_a_instance = {0};
static GPIO_TypeDef gpio_b_instance = {0};


/* Trong thuc te:
 * #define GPIOA    ((GPIO_TypeDef*)GPIOA_BASE)
 * #define GPIOB    ((GPIO_TypeDef*)GPIOB_BASE)
 */
#define GPIOA_SIM   (&gpio_a_instance)
#define GPIOB_SIM   (&gpio_b_instance)


void demo_struct_overlay() {
    printf("\n=== STRUCT OVERLAY ===\n");

    GPIO_TypeDef *GPIOA = GPIOA_SIM;

    /* Cau hinh va su dung GPIO */
    GPIOA->MODER = 0x00000001;      /* Pin 0 output */
    GPIOA->OSPEEDR = 0x00000003;    /* High speed */
    GPIOA->ODR = 0x00000001;        /* Set pin 0 */

    printf("GPIOA->MODER   = 0x%08X\n", GPIOA->MODER);
    printf("GPIOA->OSPEEDR = 0x%08X\n", GPIOA->OSPEEDR);
    printf("GPIOA->ODR     = 0x%08X\n", GPIOA->ODR);

    /* Bit manipulation */
    GPIOA->ODR |= (1 << 5);         /* Set bit 5 */
    GPIOA->ODR &= ~(1 << 0);        /* Clear bit 0 */

    printf("\nSau bit manipulation:\n");
    printf("GPIOA->ODR     = 0x%08X\n", GPIOA->ODR);

    printf("\n=> struct overlay giup code ro rang, IDE ho tro tot\n");
}


/*
 * =============================================================================
 * PHAN 5: BIT MANIPULATION
 * =============================================================================
 *
 * Cac thao tac bit thuong dung voi thanh ghi
 *
 * =============================================================================
 */


/* Macro thao tac bit */
#define SET_BIT(reg, bit)       ((reg) |= (1U << (bit)))
#define CLEAR_BIT(reg, bit)     ((reg) &= ~(1U << (bit)))
#define TOGGLE_BIT(reg, bit)    ((reg) ^= (1U << (bit)))
#define READ_BIT(reg, bit)      (((reg) >> (bit)) & 1U)

#define SET_BITS(reg, mask)     ((reg) |= (mask))
#define CLEAR_BITS(reg, mask)   ((reg) &= ~(mask))
#define MODIFY_REG(reg, mask, val)  ((reg) = ((reg) & ~(mask)) | (val))


void demo_bit_manipulation() {
    printf("\n=== BIT MANIPULATION ===\n");

    uint32_t reg = 0x00000000;

    printf("reg ban dau: 0x%08X\n", reg);

    SET_BIT(reg, 0);        /* Set bit 0 */
    printf("SET_BIT(reg, 0):    0x%08X\n", reg);

    SET_BIT(reg, 4);        /* Set bit 4 */
    printf("SET_BIT(reg, 4):    0x%08X\n", reg);

    TOGGLE_BIT(reg, 0);     /* Toggle bit 0 */
    printf("TOGGLE_BIT(reg, 0): 0x%08X\n", reg);

    printf("READ_BIT(reg, 4):   %u\n", READ_BIT(reg, 4));

    CLEAR_BIT(reg, 4);      /* Clear bit 4 */
    printf("CLEAR_BIT(reg, 4):  0x%08X\n", reg);

    /* Modify multiple bits */
    reg = 0x000000FF;
    printf("\nreg = 0x%08X\n", reg);
    MODIFY_REG(reg, 0x0F, 0x0A);     /* Thay 4 bit thap thanh 0xA */
    printf("MODIFY_REG(reg, 0x0F, 0x0A): 0x%08X\n", reg);
}


/*
 * =============================================================================
 * PHAN 6: VI DU THUC TE - GPIO DRIVER
 * =============================================================================
 */


/* Dinh nghia mode GPIO */
typedef enum {
    GPIO_MODE_INPUT = 0,
    GPIO_MODE_OUTPUT = 1,
    GPIO_MODE_ALTERNATE = 2,
    GPIO_MODE_ANALOG = 3
} GPIO_Mode;


/* Dinh nghia trang thai pin */
typedef enum {
    GPIO_PIN_RESET = 0,
    GPIO_PIN_SET = 1
} GPIO_PinState;


/* Ham cau hinh mode cho 1 pin */
void GPIO_SetPinMode(GPIO_TypeDef *GPIOx, uint8_t pin, GPIO_Mode mode) {
    /* Moi pin chiem 2 bit trong MODER */
    uint32_t position = pin * 2;
    uint32_t mask = 0x03 << position;
    uint32_t value = mode << position;

    MODIFY_REG(GPIOx->MODER, mask, value);
}


/* Ham ghi output */
void GPIO_WritePin(GPIO_TypeDef *GPIOx, uint8_t pin, GPIO_PinState state) {
    if (state == GPIO_PIN_SET) {
        GPIOx->BSRR = (1U << pin);          /* Set bit trong phan thap */
    } else {
        GPIOx->BSRR = (1U << (pin + 16));   /* Set bit trong phan cao (reset) */
    }
    /* Mo phong ODR */
    if (state == GPIO_PIN_SET) {
        GPIOx->ODR |= (1U << pin);
    } else {
        GPIOx->ODR &= ~(1U << pin);
    }
}


/* Ham doc input */
GPIO_PinState GPIO_ReadPin(GPIO_TypeDef *GPIOx, uint8_t pin) {
    return (GPIOx->IDR & (1U << pin)) ? GPIO_PIN_SET : GPIO_PIN_RESET;
}


/* Ham toggle output */
void GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint8_t pin) {
    GPIOx->ODR ^= (1U << pin);
}


void demo_gpio_driver() {
    printf("\n=== GPIO DRIVER ===\n");

    GPIO_TypeDef *GPIOA = GPIOA_SIM;

    /* Reset thanh ghi */
    GPIOA->MODER = 0;
    GPIOA->ODR = 0;
    GPIOA->IDR = 0x00000004;    /* Gia lap pin 2 dang HIGH */

    /* Cau hinh pin 0, 1, 5 la output */
    GPIO_SetPinMode(GPIOA, 0, GPIO_MODE_OUTPUT);
    GPIO_SetPinMode(GPIOA, 1, GPIO_MODE_OUTPUT);
    GPIO_SetPinMode(GPIOA, 5, GPIO_MODE_OUTPUT);

    printf("Sau cau hinh output:\n");
    printf("  GPIOA->MODER = 0x%08X\n", GPIOA->MODER);

    /* Ghi output */
    GPIO_WritePin(GPIOA, 0, GPIO_PIN_SET);
    GPIO_WritePin(GPIOA, 5, GPIO_PIN_SET);
    printf("\nSau GPIO_WritePin:\n");
    printf("  GPIOA->ODR = 0x%08X\n", GPIOA->ODR);

    /* Toggle */
    GPIO_TogglePin(GPIOA, 0);
    printf("\nSau GPIO_TogglePin(0):\n");
    printf("  GPIOA->ODR = 0x%08X\n", GPIOA->ODR);

    /* Doc input */
    GPIO_PinState state = GPIO_ReadPin(GPIOA, 2);
    printf("\nGPIO_ReadPin(2) = %d\n", state);
}


/*
 * =============================================================================
 * PHAN 7: VI DU THUC TE - UART (MO PHONG)
 * =============================================================================
 */


typedef struct {
    volatile uint32_t SR;       /* Status register */
    volatile uint32_t DR;       /* Data register */
    volatile uint32_t BRR;      /* Baud rate register */
    volatile uint32_t CR1;      /* Control register 1 */
    volatile uint32_t CR2;      /* Control register 2 */
    volatile uint32_t CR3;      /* Control register 3 */
} UART_TypeDef;


/* Bit dinh nghia */
#define UART_SR_TXE     (1U << 7)   /* TX empty */
#define UART_SR_RXNE    (1U << 5)   /* RX not empty */
#define UART_CR1_UE     (1U << 13)  /* UART enable */
#define UART_CR1_TE     (1U << 3)   /* TX enable */
#define UART_CR1_RE     (1U << 2)   /* RX enable */


static UART_TypeDef uart1_instance = {
    .SR = UART_SR_TXE,  /* Gia lap TX san sang */
    .DR = 0
};

#define UART1_SIM   (&uart1_instance)


void UART_Init(UART_TypeDef *UARTx, uint32_t baudrate) {
    /* Tinh BRR tu baudrate (don gian hoa) */
    UARTx->BRR = 16000000 / baudrate;

    /* Enable UART, TX, RX */
    UARTx->CR1 = UART_CR1_UE | UART_CR1_TE | UART_CR1_RE;

    printf("UART Init: BRR = %u, CR1 = 0x%08X\n", UARTx->BRR, UARTx->CR1);
}


void UART_SendChar(UART_TypeDef *UARTx, char c) {
    /* Cho TX empty */
    while (!(UARTx->SR & UART_SR_TXE));

    /* Gui du lieu */
    UARTx->DR = c;
}


void UART_SendString(UART_TypeDef *UARTx, const char *str) {
    while (*str) {
        UART_SendChar(UARTx, *str++);
    }
}


void demo_uart_driver() {
    printf("\n=== UART DRIVER (MO PHONG) ===\n\n");

    UART_TypeDef *UART1 = UART1_SIM;

    UART_Init(UART1, 115200);

    printf("Gui chuoi 'Hello': ");
    UART_SendString(UART1, "Hello");
    printf("OK\n");
}


int main() {
    printf("*************************************************************\n");
    printf("*               BAI 13: MEMORY-MAPPED I/O                   *\n");
    printf("*************************************************************\n");

    demo_direct_register_access();
    demo_macro_register();
    demo_struct_overlay();
    demo_bit_manipulation();
    demo_gpio_driver();
    demo_uart_driver();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. Peripheral co thanh ghi tai dia chi co dinh\n");
    printf("2. Truy cap: *(volatile uint32_t*)DIA_CHI\n");
    printf("3. Struct overlay: GPIO_TypeDef *GPIOA = (GPIO_TypeDef*)BASE\n");
    printf("4. LUON dung volatile voi thanh ghi phan cung\n");
    printf("5. Dung macro cho bit manipulation\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai13_Memory_Mapped_IO.c -o Bai13.exe
 *    Bai13.exe
 *
 * Linux/Mac:
 *    gcc Bai13_Memory_Mapped_IO.c -o Bai13
 *    ./Bai13
 *
 * =============================================================================
 */
