/*
 * =============================================================================
 *                       BAI 6: CON TRO VA HAM (FUNCTION)
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu cach truyen tham so: truyen gia tri vs truyen dia chi
 * - Biet cach tra ve con tro tu ham
 * - Hieu ve bien cuc bo va bien static
 * - Ung dung trong Embedded: truyen buffer, struct vao ham
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/*
 * =============================================================================
 * PHAN 1: TRUYEN THAM SO BANG GIA TRI (PASS BY VALUE)
 * =============================================================================
 *
 * Mac dinh, C truyen tham so bang GIA TRI:
 * - Ham nhan BAN SAO cua gia tri
 * - Thay doi trong ham KHONG anh huong bien goc
 *
 * =============================================================================
 */


void swap_by_value(int a, int b) {
    printf("  Trong ham: TRUOC swap: a = %d, b = %d\n", a, b);
    int temp = a;
    a = b;
    b = temp;
    printf("  Trong ham: SAU swap:   a = %d, b = %d\n", a, b);
}


void demo_pass_by_value() {
    printf("\n=== TRUYEN THAM SO BANG GIA TRI ===\n");

    int x = 5, y = 10;
    printf("Truoc khi goi ham: x = %d, y = %d\n", x, y);

    swap_by_value(x, y);

    printf("Sau khi goi ham:   x = %d, y = %d\n", x, y);
    printf("\n=> x va y KHONG thay doi! Ham chi thay doi ban sao.\n");
}


/*
 * =============================================================================
 * PHAN 2: TRUYEN THAM SO BANG DIA CHI (PASS BY REFERENCE/POINTER)
 * =============================================================================
 *
 * De thay doi bien goc trong ham, truyen DIA CHI cua bien:
 * - Ham nhan CON TRO tro toi bien
 * - Thay doi qua con tro SE anh huong bien goc
 *
 * =============================================================================
 */


void swap_by_pointer(int *a, int *b) {
    printf("  Trong ham: TRUOC swap: *a = %d, *b = %d\n", *a, *b);
    int temp = *a;
    *a = *b;
    *b = temp;
    printf("  Trong ham: SAU swap:   *a = %d, *b = %d\n", *a, *b);
}


void demo_pass_by_pointer() {
    printf("\n=== TRUYEN THAM SO BANG DIA CHI ===\n");

    int x = 5, y = 10;
    printf("Truoc khi goi ham: x = %d, y = %d\n", x, y);

    swap_by_pointer(&x, &y);    /* Truyen DIA CHI */

    printf("Sau khi goi ham:   x = %d, y = %d\n", x, y);
    printf("\n=> x va y DA thay doi! Ham thay doi truc tiep qua con tro.\n");
}


/*
 * =============================================================================
 * PHAN 3: TRUYEN MANG VAO HAM
 * =============================================================================
 *
 * Khi truyen mang vao ham, thuc chat la truyen CON TRO toi phan tu dau
 * => Ham co the thay doi noi dung mang goc
 *
 *    void func(int arr[])   <==>   void func(int *arr)
 *
 * =============================================================================
 */


void double_array_elements(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] *= 2;    /* Thay doi mang goc */
    }
}


/* Su dung const de bao ve mang khong bi thay doi */
void print_array(const int *arr, int size) {
    printf("Mang: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    /* arr[0] = 100;  LOI! const khong cho phep thay doi */
}


void demo_array_as_parameter() {
    printf("\n=== TRUYEN MANG VAO HAM ===\n");

    int arr[] = {1, 2, 3, 4, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Truoc khi goi ham:\n  ");
    print_array(arr, size);

    double_array_elements(arr, size);

    printf("Sau khi goi double_array_elements:\n  ");
    print_array(arr, size);

    printf("\n=> Mang goc DA bi thay doi!\n");
}


/*
 * =============================================================================
 * PHAN 4: TRA VE GIA TRI QUA THAM SO (OUTPUT PARAMETER)
 * =============================================================================
 *
 * Dung con tro de tra ve nhieu gia tri tu ham
 *
 * =============================================================================
 */


/* Ham tra ve thuong va du qua output parameter */
void divide(int dividend, int divisor, int *quotient, int *remainder) {
    if (divisor == 0) {
        *quotient = 0;
        *remainder = 0;
        return;
    }
    *quotient = dividend / divisor;
    *remainder = dividend % divisor;
}


/* Ham tim min va max trong mang */
void find_min_max(const int *arr, int size, int *min, int *max) {
    if (size <= 0) return;

    *min = *max = arr[0];

    for (int i = 1; i < size; i++) {
        if (arr[i] < *min) *min = arr[i];
        if (arr[i] > *max) *max = arr[i];
    }
}


void demo_output_parameters() {
    printf("\n=== TRA VE GIA TRI QUA THAM SO ===\n");

    int q, r;
    divide(17, 5, &q, &r);
    printf("17 / 5 = %d du %d\n", q, r);

    int arr[] = {3, 7, 1, 9, 4, 6, 8, 2, 5};
    int size = sizeof(arr) / sizeof(arr[0]);
    int min, max;

    find_min_max(arr, size, &min, &max);
    printf("Mang: ");
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");
    printf("Min = %d, Max = %d\n", min, max);
}


/*
 * =============================================================================
 * PHAN 5: TRA VE CON TRO TU HAM
 * =============================================================================
 *
 * Ham co the tra ve con tro, NHUNG phai can than:
 *
 * 1. DUNG: Tra ve con tro toi du lieu STATIC hoac HEAP
 * 2. SAI:  Tra ve con tro toi bien CUC BO (se bi huy khi ham ket thuc!)
 *
 * =============================================================================
 */


/* SAI: Tra ve con tro toi bien cuc bo */
int* bad_function() {
    int local = 42;
    return &local;      /* NGUY HIEM! local se bi huy khi ham ket thuc */
}


/* DUNG: Tra ve con tro toi bien static */
int* good_function_static() {
    static int value = 42;      /* static: ton tai suot chuong trinh */
    return &value;
}


/* DUNG: Tra ve con tro toi bo nho cap phat dong */
int* good_function_malloc(int size) {
    int *arr = (int*)malloc(size * sizeof(int));
    if (arr) {
        for (int i = 0; i < size; i++) {
            arr[i] = i + 1;
        }
    }
    return arr;     /* Nguoi goi PHAI free() sau khi dung xong */
}


/* DUNG: Tra ve con tro truyen vao */
int* find_element(int *arr, int size, int value) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == value) {
            return &arr[i];     /* Tra ve con tro toi phan tu tim thay */
        }
    }
    return NULL;    /* Khong tim thay */
}


void demo_return_pointer() {
    printf("\n=== TRA VE CON TRO TU HAM ===\n");

    /* 1. Tra ve con tro toi static */
    int *p1 = good_function_static();
    printf("1. Tra ve static: *p1 = %d\n", *p1);

    /* 2. Tra ve con tro toi malloc */
    int *p2 = good_function_malloc(5);
    if (p2) {
        printf("2. Tra ve malloc: ");
        for (int i = 0; i < 5; i++) printf("%d ", p2[i]);
        printf("\n");
        free(p2);       /* QUAN TRONG: phai giai phong! */
        p2 = NULL;
    }

    /* 3. Tra ve con tro tim thay */
    int arr[] = {10, 20, 30, 40, 50};
    int *p3 = find_element(arr, 5, 30);
    if (p3) {
        printf("3. Tim 30: tim thay tai chi so %ld, gia tri = %d\n",
               (long)(p3 - arr), *p3);
    }

    /* 4. LOI PHO BIEN: Tra ve con tro toi bien cuc bo */
    printf("\n4. SAI: Tra ve con tro toi bien cuc bo\n");
    printf("   int* bad_function() { int local = 42; return &local; }\n");
    printf("   => NGUY HIEM! Gia tri khong xac dinh (undefined behavior)\n");
}


/*
 * =============================================================================
 * PHAN 6: UNG DUNG TRONG EMBEDDED
 * =============================================================================
 */


/* Cau truc du lieu sensor */
typedef struct {
    uint16_t temperature;   /* 0.1 do C */
    uint16_t humidity;      /* 0.1 % */
    uint32_t timestamp;
} SensorData;


/* Doc du lieu sensor (mo phong) */
void read_sensor(SensorData *data) {
    /* Gia lap doc tu sensor */
    data->temperature = 256;    /* 25.6 do C */
    data->humidity = 650;       /* 65.0 % */
    data->timestamp = 1234567890;
}


/* Xu ly buffer nhan tu UART */
int process_uart_packet(uint8_t *buffer, int len, uint8_t *response, int *resp_len) {
    /*
     * Gia su packet co dinh dang:
     * [START] [CMD] [DATA...] [CHECKSUM]
     */

    if (len < 3) {
        *resp_len = 0;
        return -1;      /* Packet qua ngan */
    }

    if (buffer[0] != 0xAA) {
        *resp_len = 0;
        return -2;      /* Sai start byte */
    }

    uint8_t cmd = buffer[1];

    /* Tao response */
    response[0] = 0xAA;     /* Start */
    response[1] = cmd;      /* Echo command */
    response[2] = 0x00;     /* Status OK */
    *resp_len = 3;

    return 0;   /* Thanh cong */
}


void demo_embedded_functions() {
    printf("\n=== UNG DUNG EMBEDDED ===\n");

    /* 1. Doc du lieu sensor qua con tro */
    SensorData sensor;
    read_sensor(&sensor);
    printf("1. Doc sensor:\n");
    printf("   Nhiet do: %.1f do C\n", sensor.temperature / 10.0);
    printf("   Do am: %.1f %%\n", sensor.humidity / 10.0);
    printf("   Timestamp: %u\n", sensor.timestamp);

    /* 2. Xu ly packet UART */
    uint8_t rx_buffer[] = {0xAA, 0x01, 0x02, 0x03, 0x05};
    uint8_t tx_buffer[10];
    int tx_len;

    printf("\n2. Xu ly UART packet:\n");
    printf("   RX: ");
    for (int i = 0; i < 5; i++) printf("0x%02X ", rx_buffer[i]);
    printf("\n");

    int result = process_uart_packet(rx_buffer, 5, tx_buffer, &tx_len);
    if (result == 0) {
        printf("   TX: ");
        for (int i = 0; i < tx_len; i++) printf("0x%02X ", tx_buffer[i]);
        printf("\n");
    }
}


/*
 * =============================================================================
 * PHAN 7: CONST CORRECTNESS
 * =============================================================================
 *
 * Su dung const de:
 * - Bao ve du lieu khong bi vo tinh thay doi
 * - Lam code ro rang hon ve y dinh
 * - Cho phep compiler toi uu
 *
 * =============================================================================
 */


/* Khong thay doi mang dau vao */
int sum_array(const int *arr, int size) {
    int total = 0;
    for (int i = 0; i < size; i++) {
        total += arr[i];
        /* arr[i] = 0;  LOI BIEN DICH! */
    }
    return total;
}


/* Copy tu src (const) sang dest (khong const) */
void safe_copy(int *dest, const int *src, int size) {
    while (size--) {
        *dest++ = *src++;
    }
}


void demo_const_correctness() {
    printf("\n=== CONST CORRECTNESS ===\n");

    int arr[] = {1, 2, 3, 4, 5};
    int copy[5];
    int size = 5;

    printf("Mang goc: ");
    print_array(arr, size);

    int total = sum_array(arr, size);
    printf("Tong: %d\n", total);

    safe_copy(copy, arr, size);
    printf("Mang copy: ");
    print_array(copy, size);

    printf("\nconst int* arr: ham cam thay doi mang qua con tro\n");
    printf("=> An toan hon, code ro rang hon\n");
}


/*
 * =============================================================================
 * PHAN 8: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Viet ham tinh dien tich va chu vi hinh chu nhat
 *        void rectangle(int w, int h, int *area, int *perimeter);
 *
 * Bai 2: Viet ham tim phan tu lon nhat va chi so cua no
 *        void find_max(const int *arr, int size, int *max, int *index);
 *
 * Bai 3: Viet ham sap xep mang tang dan (dung con tro)
 *        void sort_array(int *arr, int size);
 *
 * Bai 4: Viet ham kiem tra xem chuoi co la palindrome khong
 *        int is_palindrome(const char *str);
 *
 * =============================================================================
 */


int main() {
    printf("*************************************************************\n");
    printf("*             BAI 6: CON TRO VA HAM (FUNCTION)              *\n");
    printf("*************************************************************\n");

    demo_pass_by_value();
    demo_pass_by_pointer();
    demo_array_as_parameter();
    demo_output_parameters();
    demo_return_pointer();
    demo_embedded_functions();
    demo_const_correctness();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. Truyen gia tri: ham nhan ban sao, khong doi bien goc\n");
    printf("2. Truyen dia chi: ham thay doi truc tiep bien goc\n");
    printf("3. Mang luon duoc truyen bang con tro\n");
    printf("4. KHONG tra ve con tro toi bien cuc bo!\n");
    printf("5. Dung const de bao ve du lieu dau vao\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai06_Con_Tro_Va_Ham.c -o Bai06.exe
 *    Bai06.exe
 *
 * Linux/Mac:
 *    gcc Bai06_Con_Tro_Va_Ham.c -o Bai06
 *    ./Bai06
 *
 * =============================================================================
 */
