/*
 * =============================================================================
 *                    BAI 12: FUNCTION POINTER (CON TRO HAM)
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu function pointer la gi va cach khai bao
 * - Biet cach su dung function pointer
 * - Ung dung: callback, bang ham, state machine
 * - Ung dung trong Embedded: interrupt handler, event handler
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * =============================================================================
 * PHAN 1: FUNCTION POINTER LA GI?
 * =============================================================================
 *
 * Function Pointer la con tro tro toi mot HAM
 * - Luu DIA CHI cua ham trong bo nho
 * - Co the goi ham thong qua con tro
 * - Cho phep truyen ham nhu tham so, luu ham trong mang/struct
 *
 * Cu phap khai bao:
 *    kieu_tra_ve (*ten_con_tro)(danh_sach_tham_so);
 *
 * Vi du:
 *    int (*func_ptr)(int, int);  // Con tro toi ham nhan 2 int, tra ve int
 *
 * =============================================================================
 */


/* Cac ham thong thuong */
int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide_int(int a, int b) {
    if (b == 0) return 0;
    return a / b;
}


void demo_function_pointer_basic() {
    printf("\n=== FUNCTION POINTER CO BAN ===\n");

    /* Khai bao function pointer */
    int (*operation)(int, int);

    /* Gan ham cho function pointer */
    operation = add;        /* Hoac: operation = &add; (ca 2 deu dung) */

    printf("operation = add;\n");
    printf("operation(5, 3) = %d\n", operation(5, 3));

    /* Thay doi ham */
    operation = subtract;
    printf("\noperation = subtract;\n");
    printf("operation(5, 3) = %d\n", operation(5, 3));

    operation = multiply;
    printf("\noperation = multiply;\n");
    printf("operation(5, 3) = %d\n", operation(5, 3));

    /* Goi qua cu phap day du (tuong duong) */
    printf("\n(*operation)(5, 3) = %d  (cu phap day du)\n", (*operation)(5, 3));
}


/*
 * =============================================================================
 * PHAN 2: TYPEDEF CHO FUNCTION POINTER
 * =============================================================================
 *
 * Cu phap function pointer kha phuc tap
 * => Dung typedef de don gian hoa
 *
 * =============================================================================
 */


/* Dinh nghia kieu function pointer */
typedef int (*MathOperation)(int, int);
typedef void (*PrintFunc)(const char*);


void print_message(const char *msg) {
    printf("[MSG] %s\n", msg);
}

void print_warning(const char *msg) {
    printf("[WARN] %s\n", msg);
}

void print_error(const char *msg) {
    printf("[ERR] %s\n", msg);
}


void demo_typedef_function_pointer() {
    printf("\n=== TYPEDEF CHO FUNCTION POINTER ===\n");

    /* Su dung typedef - doc gon hon */
    MathOperation op = add;
    printf("MathOperation op = add;\n");
    printf("op(10, 4) = %d\n", op(10, 4));

    PrintFunc printer = print_message;
    printer("Hello World");

    printer = print_warning;
    printer("Day la canh bao");

    printer = print_error;
    printer("Day la loi");
}


/*
 * =============================================================================
 * PHAN 3: TRUYEN FUNCTION POINTER NHU THAM SO (CALLBACK)
 * =============================================================================
 *
 * Callback la ham duoc truyen vao mot ham khac de duoc goi lai sau
 * => Cho phep tuy chinh hanh vi cua ham
 *
 * =============================================================================
 */


/* Ham tinh toan tong quat */
int calculate(int a, int b, int (*op)(int, int)) {
    return op(a, b);
}


/* Ham ap dung cho moi phan tu mang */
void array_foreach(int *arr, int size, void (*callback)(int)) {
    for (int i = 0; i < size; i++) {
        callback(arr[i]);
    }
}


/* Cac callback */
void print_value(int x) {
    printf("%d ", x);
}

void print_square(int x) {
    printf("%d ", x * x);
}

void print_double(int x) {
    printf("%d ", x * 2);
}


/* Ham loc mang voi dieu kien */
int array_filter(int *src, int *dest, int size, int (*predicate)(int)) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (predicate(src[i])) {
            dest[count++] = src[i];
        }
    }
    return count;
}


/* Cac ham dieu kien */
int is_even(int x) {
    return x % 2 == 0;
}

int is_positive(int x) {
    return x > 0;
}

int is_greater_than_5(int x) {
    return x > 5;
}


void demo_callback() {
    printf("\n=== CALLBACK (TRUYEN HAM NHU THAM SO) ===\n");

    /* Calculate voi cac phep tinh khac nhau */
    printf("calculate(10, 3, add)      = %d\n", calculate(10, 3, add));
    printf("calculate(10, 3, subtract) = %d\n", calculate(10, 3, subtract));
    printf("calculate(10, 3, multiply) = %d\n", calculate(10, 3, multiply));

    /* Array foreach */
    int arr[] = {1, 2, 3, 4, 5};
    int size = 5;

    printf("\narray_foreach voi print_value: ");
    array_foreach(arr, size, print_value);
    printf("\n");

    printf("array_foreach voi print_square: ");
    array_foreach(arr, size, print_square);
    printf("\n");

    printf("array_foreach voi print_double: ");
    array_foreach(arr, size, print_double);
    printf("\n");

    /* Array filter */
    int numbers[] = {-2, 5, 3, -1, 8, 0, 7, -4, 6};
    int filtered[10];
    int count;

    printf("\nMang goc: ");
    for (int i = 0; i < 9; i++) printf("%d ", numbers[i]);
    printf("\n");

    count = array_filter(numbers, filtered, 9, is_even);
    printf("Loc so chan: ");
    for (int i = 0; i < count; i++) printf("%d ", filtered[i]);
    printf("\n");

    count = array_filter(numbers, filtered, 9, is_positive);
    printf("Loc so duong: ");
    for (int i = 0; i < count; i++) printf("%d ", filtered[i]);
    printf("\n");
}


/*
 * =============================================================================
 * PHAN 4: MANG FUNCTION POINTER
 * =============================================================================
 *
 * Co the tao mang cac function pointer
 * => Huu ich cho menu, bang lenh, state machine
 *
 * =============================================================================
 */


void demo_function_pointer_array() {
    printf("\n=== MANG FUNCTION POINTER ===\n");

    /* Mang cac function pointer */
    MathOperation operations[] = {add, subtract, multiply, divide_int};
    const char *op_names[] = {"add", "subtract", "multiply", "divide"};

    int a = 20, b = 4;

    printf("a = %d, b = %d\n\n", a, b);

    for (int i = 0; i < 4; i++) {
        printf("operations[%d](%d, %d) = %-8s = %d\n",
               i, a, b, op_names[i], operations[i](a, b));
    }

    /* Menu don gian */
    printf("\nMenu: Nhap 0-3 de chon phep tinh\n");
    printf("  0: Cong, 1: Tru, 2: Nhan, 3: Chia\n");
    int choice = 2;     /* Gia lap nguoi dung chon */
    printf("Nguoi dung chon: %d\n", choice);
    printf("Ket qua: %d %s %d = %d\n", a, op_names[choice], b,
           operations[choice](a, b));
}


/*
 * =============================================================================
 * PHAN 5: STRUCT CHUA FUNCTION POINTER
 * =============================================================================
 *
 * Ket hop struct va function pointer de tao "doi tuong" don gian
 * => Tuong tu OOP trong C
 *
 * =============================================================================
 */


/* "Class" Calculator */
typedef struct {
    int value;
    void (*add)(struct Calculator*, int);
    void (*subtract)(struct Calculator*, int);
    void (*multiply)(struct Calculator*, int);
    int (*get_value)(struct Calculator*);
    void (*reset)(struct Calculator*);
} Calculator;


/* Cac "method" */
void calc_add(Calculator *self, int x) {
    self->value += x;
}

void calc_subtract(Calculator *self, int x) {
    self->value -= x;
}

void calc_multiply(Calculator *self, int x) {
    self->value *= x;
}

int calc_get_value(Calculator *self) {
    return self->value;
}

void calc_reset(Calculator *self) {
    self->value = 0;
}


/* "Constructor" */
Calculator create_calculator() {
    Calculator calc;
    calc.value = 0;
    calc.add = calc_add;
    calc.subtract = calc_subtract;
    calc.multiply = calc_multiply;
    calc.get_value = calc_get_value;
    calc.reset = calc_reset;
    return calc;
}


void demo_struct_with_function_pointer() {
    printf("\n=== STRUCT CHUA FUNCTION POINTER ===\n");

    Calculator calc = create_calculator();

    printf("calc.value ban dau: %d\n", calc.get_value(&calc));

    calc.add(&calc, 10);
    printf("Sau add(10): %d\n", calc.get_value(&calc));

    calc.multiply(&calc, 3);
    printf("Sau multiply(3): %d\n", calc.get_value(&calc));

    calc.subtract(&calc, 5);
    printf("Sau subtract(5): %d\n", calc.get_value(&calc));

    calc.reset(&calc);
    printf("Sau reset(): %d\n", calc.get_value(&calc));

    printf("\n=> Tuong tu OOP: calc.method(&calc, param)\n");
}


/*
 * =============================================================================
 * PHAN 6: UNG DUNG TRONG EMBEDDED
 * =============================================================================
 */


/* 1. CALLBACK CHO SU KIEN (EVENT HANDLER) */
typedef void (*EventCallback)(void);

/* Mo phong cac callback */
EventCallback button_callback = NULL;
EventCallback timer_callback = NULL;
EventCallback uart_rx_callback = NULL;


void register_button_callback(EventCallback cb) {
    button_callback = cb;
}

void register_timer_callback(EventCallback cb) {
    timer_callback = cb;
}


/* Mo phong nguoi dung dang ky callback */
void on_button_pressed(void) {
    printf("  [EVENT] Button pressed!\n");
}

void on_timer_expired(void) {
    printf("  [EVENT] Timer expired!\n");
}


/* Mo phong xu ly ngat */
void button_isr(void) {
    if (button_callback) {
        button_callback();
    }
}

void timer_isr(void) {
    if (timer_callback) {
        timer_callback();
    }
}


/* 2. BANG LENH (COMMAND TABLE) */
typedef struct {
    const char *command;
    void (*handler)(const char *args);
} CommandEntry;


void cmd_help(const char *args) {
    printf("  Cac lenh: help, status, set, reset\n");
}

void cmd_status(const char *args) {
    printf("  Trang thai: OK\n");
}

void cmd_set(const char *args) {
    printf("  Thiet lap: %s\n", args ? args : "(khong co tham so)");
}

void cmd_reset(const char *args) {
    printf("  Reset he thong...\n");
}


CommandEntry command_table[] = {
    {"help",   cmd_help},
    {"status", cmd_status},
    {"set",    cmd_set},
    {"reset",  cmd_reset},
    {NULL,     NULL}     /* Ket thuc bang */
};


void process_command(const char *cmd, const char *args) {
    for (int i = 0; command_table[i].command != NULL; i++) {
        if (strcmp(cmd, command_table[i].command) == 0) {
            command_table[i].handler(args);
            return;
        }
    }
    printf("  Lenh khong hop le: %s\n", cmd);
}


/* 3. STATE MACHINE */
typedef enum {
    STATE_IDLE,
    STATE_RUNNING,
    STATE_PAUSED,
    STATE_STOPPED,
    STATE_COUNT
} State;

typedef void (*StateHandler)(void);


void state_idle(void) {
    printf("  [STATE] IDLE - Cho lenh\n");
}

void state_running(void) {
    printf("  [STATE] RUNNING - Dang chay\n");
}

void state_paused(void) {
    printf("  [STATE] PAUSED - Tam dung\n");
}

void state_stopped(void) {
    printf("  [STATE] STOPPED - Da dung\n");
}


StateHandler state_handlers[STATE_COUNT] = {
    state_idle,
    state_running,
    state_paused,
    state_stopped
};


void run_state(State state) {
    if (state < STATE_COUNT && state_handlers[state]) {
        state_handlers[state]();
    }
}


void demo_embedded_function_pointer() {
    printf("\n=== UNG DUNG EMBEDDED ===\n");

    /* 1. Event callback */
    printf("\n1. EVENT CALLBACK:\n");
    register_button_callback(on_button_pressed);
    register_timer_callback(on_timer_expired);

    printf("  Mo phong button ISR:\n");
    button_isr();

    printf("  Mo phong timer ISR:\n");
    timer_isr();

    /* 2. Command table */
    printf("\n2. COMMAND TABLE:\n");
    process_command("help", NULL);
    process_command("status", NULL);
    process_command("set", "value=100");
    process_command("unknown", NULL);

    /* 3. State machine */
    printf("\n3. STATE MACHINE:\n");
    run_state(STATE_IDLE);
    run_state(STATE_RUNNING);
    run_state(STATE_PAUSED);
    run_state(STATE_STOPPED);
}


/*
 * =============================================================================
 * PHAN 7: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Viet ham sort tong quat voi callback so sanh
 *        void sort(int *arr, int size, int (*compare)(int, int));
 *
 * Bai 2: Implement menu voi mang function pointer
 *        Cac chuc nang: View, Add, Delete, Exit
 *
 * Bai 3: Tao "class" LED voi cac method: on, off, toggle, blink
 *
 * Bai 4: Implement state machine cho may ban hang tu dong
 *        States: IDLE, SELECTING, PAYING, DISPENSING
 *
 * =============================================================================
 */


int main() {
    printf("*************************************************************\n");
    printf("*          BAI 12: FUNCTION POINTER (CON TRO HAM)           *\n");
    printf("*************************************************************\n");

    demo_function_pointer_basic();
    demo_typedef_function_pointer();
    demo_callback();
    demo_function_pointer_array();
    demo_struct_with_function_pointer();
    demo_embedded_function_pointer();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. Function pointer luu dia chi cua ham\n");
    printf("2. Cu phap: kieu_tra_ve (*ten)(tham_so)\n");
    printf("3. Dung typedef de don gian hoa\n");
    printf("4. Callback: truyen ham nhu tham so\n");
    printf("5. Ung dung: event handler, command table, state machine\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai12_Function_Pointer.c -o Bai12.exe
 *    Bai12.exe
 *
 * Linux/Mac:
 *    gcc Bai12_Function_Pointer.c -o Bai12
 *    ./Bai12
 *
 * =============================================================================
 */
