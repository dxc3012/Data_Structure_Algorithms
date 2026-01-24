/*
 * =============================================================================
 *              BAI 11: VOLATILE VA CONST TRONG EMBEDDED
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu tu khoa volatile va tai sao can trong Embedded
 * - Hieu cac dang const voi con tro
 * - Ket hop volatile va const
 * - Ung dung thuc te trong lap trinh MCU
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdint.h>

/*
 * =============================================================================
 * PHAN 1: TU KHOA VOLATILE
 * =============================================================================
 *
 * volatile noi voi compiler:
 * "Gia tri cua bien nay co the thay doi BAT NGO, ngoai tam kiem soat cua code"
 *
 * Khi nao bien thay doi "bat ngo"?
 * 1. Thanh ghi phan cung (hardware register)
 * 2. Bien bi thay doi boi interrupt (ngat)
 * 3. Bien dung chung giua nhieu thread
 * 4. Memory-mapped I/O
 *
 * Neu KHONG dung volatile:
 * - Compiler co the TOI UU hoa va CACHE gia tri trong thanh ghi CPU
 * - Code co the khong doc gia tri moi nhat tu bo nho
 * - Chuong trinh chay sai!
 *
 * =============================================================================
 */


/* Mo phong thanh ghi trang thai GPIO */
volatile uint8_t GPIO_STATUS = 0;   /* Gia lap thanh ghi phan cung */


/* Mo phong doc thanh ghi KHONG dung volatile (SAI!) */
void demo_without_volatile() {
    printf("\n=== KHONG DUNG VOLATILE (MINH HOA) ===\n");

    uint8_t status = 0;     /* Khong co volatile */

    printf("Gia su day la code:\n");
    printf("  while (status == 0) { /* cho */ }\n\n");

    printf("Van de:\n");
    printf("  - Compiler thay status khong doi trong vong lap\n");
    printf("  - Compiler co the toi uu thanh: if (status == 0) while(1);\n");
    printf("  - Vong lap chay vo han du status thay doi boi interrupt!\n");
}


/* Mo phong doc thanh ghi DUNG volatile (DUNG!) */
void demo_with_volatile() {
    printf("\n=== DUNG VOLATILE (MINH HOA) ===\n");

    volatile uint8_t status = 0;    /* Co volatile */

    printf("Gia su day la code:\n");
    printf("  volatile uint8_t status = 0;\n");
    printf("  while (status == 0) { /* cho */ }\n\n");

    printf("Voi volatile:\n");
    printf("  - Compiler KHONG duoc cache gia tri\n");
    printf("  - Moi lan truy cap, PHAI doc tu bo nho\n");
    printf("  - Khi interrupt thay doi status, vong lap se thoat\n");
}


/*
 * =============================================================================
 * PHAN 2: CAC TRUONG HOP CAN DUNG VOLATILE
 * =============================================================================
 */


/* 1. Thanh ghi phan cung */
#define UART_STATUS_REG     (*(volatile uint8_t*)0x40001000)
#define UART_DATA_REG       (*(volatile uint8_t*)0x40001004)

/* 2. Bien thay doi boi interrupt */
volatile uint8_t rx_flag = 0;
volatile uint8_t rx_data = 0;

/* Mo phong ham xu ly ngat UART */
void UART_IRQHandler(void) {
    /* Duoc goi khi co du lieu den */
    rx_flag = 1;
    rx_data = 0x55;     /* Gia lap doc du lieu */
}


/* 3. Bien dung chung giua cac thread/task */
volatile int shared_counter = 0;


void demo_volatile_usage() {
    printf("\n=== CAC TRUONG HOP CAN VOLATILE ===\n\n");

    printf("1. THANH GHI PHAN CUNG:\n");
    printf("   #define UART_STATUS (*(volatile uint8_t*)0x40001000)\n");
    printf("   while (!(UART_STATUS & 0x01)); // Cho co du lieu\n\n");

    printf("2. BIEN THAY DOI BOI INTERRUPT:\n");
    printf("   volatile uint8_t rx_flag = 0;\n");
    printf("   // Trong main:\n");
    printf("   while (!rx_flag); // Cho ngat\n");
    printf("   // Trong ISR:\n");
    printf("   rx_flag = 1;\n\n");

    printf("3. BIEN CHIA SE GIUA THREAD:\n");
    printf("   volatile int counter = 0;\n");
    printf("   // Thread 1 tang, Thread 2 doc\n");
}


/*
 * =============================================================================
 * PHAN 3: TU KHOA CONST VOI CON TRO
 * =============================================================================
 *
 * Co 3 vi tri dat const voi con tro:
 *
 * 1. const int *p       - Con tro toi hang (pointer to const)
 *    int const *p       - Tuong duong
 *    => Khong the thay doi GIA TRI qua con tro
 *    => CO THE thay doi con tro (tro di noi khac)
 *
 * 2. int * const p      - Con tro hang (const pointer)
 *    => CO THE thay doi gia tri qua con tro
 *    => KHONG the thay doi con tro
 *
 * 3. const int * const p - Ca hai deu hang
 *    => KHONG the thay doi gi ca
 *
 * Meo nho: Doc tu phai sang trai
 *    const int *p   -> p la con tro toi int hang
 *    int * const p  -> p la con tro hang toi int
 *
 * =============================================================================
 */


void demo_const_pointer_to_const() {
    printf("\n=== CONST INT *P (POINTER TO CONST) ===\n");

    int x = 10;
    int y = 20;
    const int *p = &x;      /* Con tro toi hang */

    printf("const int *p = &x;\n");
    printf("  *p = %d\n", *p);

    /* *p = 100;     LOI! Khong the thay doi gia tri qua p */
    printf("  *p = 100;   // LOI! Khong sua duoc gia tri\n");

    p = &y;         /* DUOC! Co the thay doi con tro */
    printf("  p = &y;     // DUOC! Thay doi con tro\n");
    printf("  *p = %d\n", *p);

    printf("\n=> Dung khi muon doc du lieu nhung khong sua\n");
    printf("   VD: void print_array(const int *arr, int size);\n");
}


void demo_const_pointer() {
    printf("\n=== INT * CONST P (CONST POINTER) ===\n");

    int x = 10;
    int y = 20;
    int * const p = &x;     /* Con tro hang */

    printf("int * const p = &x;\n");
    printf("  *p = %d\n", *p);

    *p = 100;       /* DUOC! Co the thay doi gia tri */
    printf("  *p = 100;   // DUOC! Thay doi gia tri\n");
    printf("  x = %d\n", x);

    /* p = &y;      LOI! Khong the thay doi con tro */
    printf("  p = &y;     // LOI! Khong thay doi duoc con tro\n");

    printf("\n=> Con tro luon tro toi cung 1 dia chi\n");
    printf("   VD: Thanh ghi co dinh trong Embedded\n");
}


void demo_const_pointer_to_const_value() {
    printf("\n=== CONST INT * CONST P (CA HAI HANG) ===\n");

    int x = 10;
    const int * const p = &x;

    printf("const int * const p = &x;\n");
    printf("  *p = %d\n", *p);

    /* *p = 100;    LOI! */
    /* p = &y;      LOI! */
    printf("  *p = 100;   // LOI!\n");
    printf("  p = &y;     // LOI!\n");

    printf("\n=> Khong thay doi duoc gi ca\n");
    printf("   VD: Doc thanh ghi read-only\n");
}


/*
 * =============================================================================
 * PHAN 4: BANG TOM TAT CONST VOI CON TRO
 * =============================================================================
 *
 * | Khai bao              | Thay doi *p | Thay doi p | Y nghia           |
 * |-----------------------|-------------|------------|-------------------|
 * | int *p                | DUOC        | DUOC       | Binh thuong       |
 * | const int *p          | KHONG       | DUOC       | Chi doc gia tri   |
 * | int * const p         | DUOC        | KHONG      | Con tro co dinh   |
 * | const int * const p   | KHONG       | KHONG      | Hoan toan co dinh |
 *
 * =============================================================================
 */


void demo_const_summary() {
    printf("\n=== TOM TAT CONST VOI CON TRO ===\n\n");

    printf("| Khai bao              | Sua *p | Sua p  | Y nghia           |\n");
    printf("|-----------------------|--------|--------|-------------------|\n");
    printf("| int *p                | DUOC   | DUOC   | Binh thuong       |\n");
    printf("| const int *p          | KHONG  | DUOC   | Chi doc gia tri   |\n");
    printf("| int * const p         | DUOC   | KHONG  | Con tro co dinh   |\n");
    printf("| const int * const p   | KHONG  | KHONG  | Hoan toan co dinh |\n");
}


/*
 * =============================================================================
 * PHAN 5: KET HOP VOLATILE VA CONST
 * =============================================================================
 *
 * volatile const (hoac const volatile) dung khi:
 * - Gia tri co the thay doi BAT NGO (boi phan cung)
 * - Nhung CODE khong duoc phep thay doi
 *
 * Vi du: Thanh ghi trang thai chi doc (read-only status register)
 *
 * =============================================================================
 */


/* Thanh ghi trang thai chi doc */
#define STATUS_REG      (*(volatile const uint8_t*)0x40002000)

/* Thanh ghi du lieu doc/ghi */
#define DATA_REG        (*(volatile uint8_t*)0x40002004)

/* Thanh ghi dieu khien chi ghi */
/* Trong thuc te, dung volatile cho ca doc va ghi */


void demo_volatile_const() {
    printf("\n=== KET HOP VOLATILE VA CONST ===\n\n");

    printf("volatile const uint8_t *p:\n");
    printf("  - volatile: Gia tri co the thay doi bat ngo (boi hardware)\n");
    printf("  - const: Code khong duoc phep ghi\n\n");

    printf("Vi du:\n");
    printf("  #define STATUS_REG (*(volatile const uint8_t*)0x40002000)\n");
    printf("  uint8_t status = STATUS_REG;  // DUOC - doc\n");
    printf("  STATUS_REG = 0xFF;            // LOI - khong ghi duoc\n\n");

    printf("Ung dung:\n");
    printf("  - Thanh ghi trang thai (status register)\n");
    printf("  - Thanh ghi ID chip\n");
    printf("  - Bo nho ROM\n");
}


/*
 * =============================================================================
 * PHAN 6: UNG DUNG TRONG EMBEDDED
 * =============================================================================
 */


/* Mo phong cau truc thanh ghi GPIO */
typedef struct {
    volatile uint32_t MODER;    /* Mode register - doc/ghi */
    volatile uint32_t OTYPER;   /* Output type - doc/ghi */
    volatile uint32_t OSPEEDR;  /* Speed - doc/ghi */
    volatile uint32_t PUPDR;    /* Pull-up/pull-down - doc/ghi */
    volatile const uint32_t IDR;    /* Input data - chi doc */
    volatile uint32_t ODR;      /* Output data - doc/ghi */
    volatile uint32_t BSRR;     /* Bit set/reset - chi ghi */
} GPIO_TypeDef;


/* Dia chi gia lap */
static GPIO_TypeDef gpio_port_a = {0};


void demo_embedded_volatile_const() {
    printf("\n=== EMBEDDED: THANH GHI GPIO ===\n\n");

    /* Tro toi "thanh ghi" */
    volatile GPIO_TypeDef *GPIOA = &gpio_port_a;

    /* Cau hinh output */
    GPIOA->MODER = 0x01;        /* Pin 0 la output */
    printf("Cau hinh GPIOA->MODER = 0x%08X\n", GPIOA->MODER);

    /* Doc trang thai input */
    uint32_t input_status = GPIOA->IDR;
    printf("Doc GPIOA->IDR = 0x%08X\n", input_status);

    /* Ghi output */
    GPIOA->ODR = 0x01;          /* Bat pin 0 */
    printf("Ghi GPIOA->ODR = 0x%08X\n", GPIOA->ODR);

    printf("\nGiai thich:\n");
    printf("  - volatile: Moi truy cap phai doc/ghi thuc su vao thanh ghi\n");
    printf("  - IDR la const: Chi doc duoc, ghi se bao loi\n");
}


/* Ham cho voi volatile */
void delay_volatile(volatile uint32_t count) {
    while (count--) {
        /* Compiler khong duoc bo qua vong lap nay */
    }
}


/* Ham cho KHONG co volatile (co the bi toi uu hoa!) */
void delay_no_volatile(uint32_t count) {
    while (count--) {
        /* Compiler CO THE bo vong lap nay vi khong co tac dung gi */
    }
}


void demo_delay_volatile() {
    printf("\n=== DELAY VOI VOLATILE ===\n\n");

    printf("void delay_volatile(volatile uint32_t count) {\n");
    printf("    while (count--) { }\n");
    printf("}\n\n");

    printf("Tai sao can volatile?\n");
    printf("  - Khong co volatile, compiler thay vong lap khong lam gi\n");
    printf("  - Compiler co the XOA HOAN TOAN vong lap (toi uu hoa)\n");
    printf("  - Voi volatile, compiler PHAI giu vong lap\n");
}


/*
 * =============================================================================
 * PHAN 7: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Dinh nghia thanh ghi UART voi volatile
 *        volatile uint8_t * const UART_TX = (volatile uint8_t*)0x40004000;
 *
 * Bai 2: Viet ham doc ADC su dung volatile
 *        uint16_t read_adc(volatile uint16_t *adc_reg);
 *
 * Bai 3: Tao struct cau hinh LED voi const va volatile phu hop
 *
 * Bai 4: Viet ham gui chuoi qua UART dung const cho chuoi
 *        void uart_send(const char *str);
 *
 * =============================================================================
 */


int main() {
    printf("*************************************************************\n");
    printf("*         BAI 11: VOLATILE VA CONST TRONG EMBEDDED          *\n");
    printf("*************************************************************\n");

    demo_without_volatile();
    demo_with_volatile();
    demo_volatile_usage();

    demo_const_pointer_to_const();
    demo_const_pointer();
    demo_const_pointer_to_const_value();
    demo_const_summary();

    demo_volatile_const();
    demo_embedded_volatile_const();
    demo_delay_volatile();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. volatile: Bien co the thay doi bat ngo, khong cache\n");
    printf("2. Dung volatile cho: thanh ghi, bien interrupt, shared var\n");
    printf("3. const int *p: Khong sua gia tri, sua duoc con tro\n");
    printf("4. int * const p: Sua gia tri, khong sua con tro\n");
    printf("5. volatile const: Phan cung thay doi, code chi doc\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai11_Volatile_Va_Const.c -o Bai11.exe
 *    Bai11.exe
 *
 * Linux/Mac:
 *    gcc Bai11_Volatile_Va_Const.c -o Bai11
 *    ./Bai11
 *
 * =============================================================================
 */
