/*
 * =============================================================================
 *              BAI 15: CAC LOI THUONG GAP VOI CON TRO
 * =============================================================================
 *
 * Muc tieu:
 * - Nhan biet cac loi pho bien khi lam viec voi con tro
 * - Hieu nguyen nhan va cach phong tranh
 * - Best practices khi su dung con tro
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/*
 * =============================================================================
 * LOI 1: UNINITIALIZED POINTER (CON TRO CHUA KHOI TAO)
 * =============================================================================
 *
 * Van de: Con tro chua duoc gan gia tri, tro toi dia chi ngau nhien
 * Hau qua: Undefined behavior, crash, doc/ghi vung nho khong hop le
 *
 * =============================================================================
 */


void demo_uninitialized_pointer() {
    printf("\n=== LOI 1: UNINITIALIZED POINTER ===\n\n");

    printf("SAI:\n");
    printf("  int *p;           // Con tro chua khoi tao\n");
    printf("  *p = 10;          // LOI! p tro toi dia chi ngau nhien\n\n");

    printf("DUNG:\n");
    printf("  int *p = NULL;    // Khoi tao = NULL\n");
    printf("  // hoac\n");
    printf("  int x = 10;\n");
    printf("  int *p = &x;      // Khoi tao tro toi bien hop le\n\n");

    /* Minh hoa cach dung */
    int *p = NULL;      /* LUON khoi tao */

    if (p != NULL) {
        /* Chi dereference khi p hop le */
        printf("*p = %d\n", *p);
    } else {
        printf("p la NULL, khong dereference.\n");
    }
}


/*
 * =============================================================================
 * LOI 2: DANGLING POINTER (CON TRO TREO)
 * =============================================================================
 *
 * Van de: Con tro tro toi vung nho da bi giai phong hoac khong con hop le
 * Nguyen nhan:
 *   - Goi free() nhung van su dung con tro
 *   - Tra ve con tro toi bien cuc bo
 *   - Bien ra khoi scope nhung con tro van ton tai
 *
 * =============================================================================
 */


int* create_dangling_pointer_BAD() {
    int local = 42;
    return &local;      /* SAI! local bi huy khi ham ket thuc */
}


int* create_pointer_GOOD() {
    static int value = 42;      /* static ton tai suot chuong trinh */
    return &value;
}


void demo_dangling_pointer() {
    printf("\n=== LOI 2: DANGLING POINTER ===\n\n");

    /* Truong hop 1: free() roi van dung */
    printf("Truong hop 1: free() roi van dung\n");
    printf("  SAI:\n");
    printf("    int *p = malloc(sizeof(int));\n");
    printf("    *p = 10;\n");
    printf("    free(p);\n");
    printf("    *p = 20;        // LOI! p la dangling pointer\n\n");

    printf("  DUNG:\n");
    printf("    int *p = malloc(sizeof(int));\n");
    printf("    *p = 10;\n");
    printf("    free(p);\n");
    printf("    p = NULL;       // Gan NULL sau khi free\n\n");

    /* Truong hop 2: Tra ve dia chi bien cuc bo */
    printf("Truong hop 2: Tra ve dia chi bien cuc bo\n");
    printf("  SAI:\n");
    printf("    int* func() {\n");
    printf("        int local = 42;\n");
    printf("        return &local;  // local bi huy!\n");
    printf("    }\n\n");

    printf("  DUNG: Dung static hoac malloc\n");
    printf("    int* func() {\n");
    printf("        static int value = 42;\n");
    printf("        return &value;  // OK - static ton tai\n");
    printf("    }\n\n");

    /* Minh hoa cach lam dung */
    int *p = (int*)malloc(sizeof(int));
    if (p) {
        *p = 100;
        printf("*p = %d\n", *p);
        free(p);
        p = NULL;       /* Best practice: gan NULL sau free */
    }
}


/*
 * =============================================================================
 * LOI 3: MEMORY LEAK (RO RI BO NHO)
 * =============================================================================
 *
 * Van de: Cap phat bo nho nhung khong giai phong
 * Hau qua: Bo nho bi chiem dung, het RAM, chuong trinh crash
 *
 * =============================================================================
 */


void demo_memory_leak() {
    printf("\n=== LOI 3: MEMORY LEAK ===\n\n");

    printf("SAI:\n");
    printf("  void func() {\n");
    printf("      int *p = malloc(100);\n");
    printf("      // ... su dung p\n");
    printf("      // KHONG goi free(p) -> Memory leak!\n");
    printf("  }\n\n");

    printf("SAI 2: Mat con tro truoc khi free\n");
    printf("  int *p = malloc(100);\n");
    printf("  p = malloc(200);      // Mat con tro cu -> leak 100 bytes\n\n");

    printf("DUNG:\n");
    printf("  void func() {\n");
    printf("      int *p = malloc(100);\n");
    printf("      if (p == NULL) return;\n");
    printf("      // ... su dung p\n");
    printf("      free(p);          // LUON giai phong\n");
    printf("      p = NULL;\n");
    printf("  }\n\n");

    printf("Best practices:\n");
    printf("  - Moi malloc() phai co free() tuong ung\n");
    printf("  - Trong Embedded: Han che dung malloc, dung static allocation\n");
    printf("  - Dung memory pool neu can cap phat dong\n");
}


/*
 * =============================================================================
 * LOI 4: BUFFER OVERFLOW (TRAN BUFFER)
 * =============================================================================
 *
 * Van de: Ghi/doc ngoai pham vi mang/buffer
 * Hau qua: Ghi de du lieu khac, crash, lo hong bao mat
 *
 * =============================================================================
 */


void demo_buffer_overflow() {
    printf("\n=== LOI 4: BUFFER OVERFLOW ===\n\n");

    printf("SAI:\n");
    printf("  char buf[10];\n");
    printf("  strcpy(buf, \"Hello World!\");  // 13 ky tu > 10 -> overflow!\n\n");

    printf("SAI 2:\n");
    printf("  int arr[5];\n");
    printf("  for (int i = 0; i <= 5; i++) {  // i <= 5 thay vi i < 5\n");
    printf("      arr[i] = i;    // arr[5] la ngoai mang!\n");
    printf("  }\n\n");

    printf("DUNG:\n");
    printf("  char buf[10];\n");
    printf("  strncpy(buf, \"Hello World!\", sizeof(buf) - 1);\n");
    printf("  buf[sizeof(buf) - 1] = '\\0';   // Dam bao null-terminated\n\n");

    printf("DUNG 2:\n");
    printf("  int arr[5];\n");
    printf("  for (int i = 0; i < 5; i++) {   // i < 5, khong phai <=\n");
    printf("      arr[i] = i;\n");
    printf("  }\n\n");

    /* Minh hoa cach dung */
    char buffer[10];
    const char *long_string = "Hello World!";

    strncpy(buffer, long_string, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    printf("buffer = \"%s\" (cat bot de vua)\n", buffer);
}


/*
 * =============================================================================
 * LOI 5: NULL POINTER DEREFERENCE
 * =============================================================================
 *
 * Van de: Truy cap vung nho thong qua con tro NULL
 * Hau qua: Crash (segmentation fault)
 *
 * =============================================================================
 */


void demo_null_dereference() {
    printf("\n=== LOI 5: NULL POINTER DEREFERENCE ===\n\n");

    printf("SAI:\n");
    printf("  int *p = NULL;\n");
    printf("  *p = 10;          // CRASH! Truy cap dia chi 0\n\n");

    printf("SAI 2:\n");
    printf("  int *p = malloc(sizeof(int));\n");
    printf("  *p = 10;          // Khong kiem tra malloc tra ve NULL!\n\n");

    printf("DUNG:\n");
    printf("  int *p = malloc(sizeof(int));\n");
    printf("  if (p != NULL) {  // LUON kiem tra truoc khi dung\n");
    printf("      *p = 10;\n");
    printf("  }\n\n");

    /* Minh hoa */
    int *p = NULL;

    /* Kiem tra truoc khi dereference */
    if (p) {
        *p = 10;
    } else {
        printf("p la NULL, khong truy cap.\n");
    }

    /* Kiem tra malloc */
    int *q = (int*)malloc(sizeof(int));
    if (q == NULL) {
        printf("malloc that bai!\n");
    } else {
        *q = 100;
        printf("*q = %d\n", *q);
        free(q);
    }
}


/*
 * =============================================================================
 * LOI 6: DOUBLE FREE
 * =============================================================================
 *
 * Van de: Goi free() 2 lan cho cung mot vung nho
 * Hau qua: Undefined behavior, crash, heap corruption
 *
 * =============================================================================
 */


void demo_double_free() {
    printf("\n=== LOI 6: DOUBLE FREE ===\n\n");

    printf("SAI:\n");
    printf("  int *p = malloc(sizeof(int));\n");
    printf("  free(p);\n");
    printf("  free(p);          // LOI! Double free\n\n");

    printf("SAI 2: Shallow copy\n");
    printf("  int *p = malloc(sizeof(int));\n");
    printf("  int *q = p;       // q va p tro cung vung nho\n");
    printf("  free(p);\n");
    printf("  free(q);          // LOI! Vung nho da free qua p\n\n");

    printf("DUNG:\n");
    printf("  int *p = malloc(sizeof(int));\n");
    printf("  free(p);\n");
    printf("  p = NULL;         // Gan NULL sau free\n");
    printf("  free(p);          // An toan - free(NULL) khong lam gi\n\n");

    /* Minh hoa */
    int *p = (int*)malloc(sizeof(int));
    free(p);
    p = NULL;       /* Best practice */
    free(p);        /* An toan - free(NULL) khong lam gi */
    printf("free(NULL) an toan, khong crash.\n");
}


/*
 * =============================================================================
 * LOI 7: MISALIGNED POINTER
 * =============================================================================
 *
 * Van de: Con tro khong can chinh dung alignment
 * Hau qua: Crash tren mot so MCU, hieu suat kem
 *
 * =============================================================================
 */


void demo_misaligned_pointer() {
    printf("\n=== LOI 7: MISALIGNED POINTER ===\n\n");

    printf("Van de:\n");
    printf("  - int (4 bytes) thuong can dia chi chia het cho 4\n");
    printf("  - uint32_t can dia chi chia het cho 4\n");
    printf("  - Mot so MCU (ARM Cortex-M0) crash khi misaligned\n\n");

    printf("SAI:\n");
    printf("  char buf[10];\n");
    printf("  int *p = (int*)&buf[1];   // Dia chi khong chia het cho 4\n");
    printf("  *p = 100;                 // Co the crash!\n\n");

    printf("DUNG:\n");
    printf("  char buf[10];\n");
    printf("  int value = 100;\n");
    printf("  memcpy(&buf[1], &value, sizeof(int));  // An toan\n\n");

    /* Minh hoa */
    uint8_t buffer[10] = {0};
    uint32_t value = 0x12345678;

    /* Cach an toan: dung memcpy */
    memcpy(&buffer[1], &value, sizeof(uint32_t));

    printf("buffer sau memcpy: ");
    for (int i = 0; i < 10; i++) {
        printf("%02X ", buffer[i]);
    }
    printf("\n");
}


/*
 * =============================================================================
 * LOI 8: WRONG POINTER TYPE
 * =============================================================================
 *
 * Van de: Ep kieu con tro khong dung
 * Hau qua: Doc/ghi sai kich thuoc, gia tri sai
 *
 * =============================================================================
 */


void demo_wrong_pointer_type() {
    printf("\n=== LOI 8: WRONG POINTER TYPE ===\n\n");

    printf("SAI:\n");
    printf("  int x = 0x12345678;\n");
    printf("  char *p = (char*)&x;\n");
    printf("  // *p chi doc 1 byte, khong phai 4 bytes!\n\n");

    printf("Van de:\n");
    printf("  - sizeof(char) = 1, sizeof(int) = 4\n");
    printf("  - Pointer arithmetic khac nhau\n");
    printf("  - Doc/ghi sai kich thuoc\n\n");

    /* Minh hoa */
    int x = 0x12345678;
    int *pi = &x;
    char *pc = (char*)&x;

    printf("x = 0x%08X\n", x);
    printf("*pi (int*) = 0x%08X\n", *pi);
    printf("*pc (char*) = 0x%02X (chi 1 byte!)\n", (unsigned char)*pc);

    printf("\nDay la tinh nang (doc tung byte) nhung de gay loi neu khong can than.\n");
}


/*
 * =============================================================================
 * LOI 9: POINTER TO STACK IN ASYNC CONTEXT
 * =============================================================================
 *
 * Van de: Truyen con tro toi bien stack vao callback/ISR
 * Hau qua: Khi callback chay, bien da khong con ton tai
 *
 * =============================================================================
 */


typedef void (*Callback)(int *data);

/* Mo phong dang ky callback */
static Callback registered_callback = NULL;
static int *registered_data = NULL;

void register_callback(Callback cb, int *data) {
    registered_callback = cb;
    registered_data = data;
}


void demo_async_pointer() {
    printf("\n=== LOI 9: POINTER TO STACK IN ASYNC ===\n\n");

    printf("SAI:\n");
    printf("  void setup() {\n");
    printf("      int local = 100;\n");
    printf("      register_callback(my_callback, &local);\n");
    printf("  }   // local bi huy o day!\n");
    printf("  // Khi callback chay, &local khong hop le\n\n");

    printf("DUNG: Dung static hoac global\n");
    printf("  static int persistent = 100;\n");
    printf("  register_callback(my_callback, &persistent);\n\n");

    printf("Trong Embedded:\n");
    printf("  - ISR chay bat cu luc nao\n");
    printf("  - DMA ghi vao buffer trong khi main chay\n");
    printf("  - Buffer PHAI la global hoac static\n");
}


/*
 * =============================================================================
 * PHAN 10: BEST PRACTICES
 * =============================================================================
 */


void demo_best_practices() {
    printf("\n=== BEST PRACTICES ===\n\n");

    printf("1. LUON khoi tao con tro = NULL\n");
    printf("   int *p = NULL;\n\n");

    printf("2. LUON kiem tra NULL truoc khi dereference\n");
    printf("   if (p != NULL) { *p = 10; }\n\n");

    printf("3. LUON kiem tra ket qua malloc\n");
    printf("   int *p = malloc(size);\n");
    printf("   if (p == NULL) { /* xu ly loi */ }\n\n");

    printf("4. LUON gan NULL sau khi free\n");
    printf("   free(p);\n");
    printf("   p = NULL;\n\n");

    printf("5. Dung const khi khong can thay doi\n");
    printf("   void print(const int *arr, int size);\n\n");

    printf("6. Dung sizeof de tinh kich thuoc\n");
    printf("   malloc(n * sizeof(int));  // Khong phai malloc(n * 4)\n\n");

    printf("7. Kiem tra bounds khi truy cap mang\n");
    printf("   if (i >= 0 && i < size) { arr[i] = val; }\n\n");

    printf("8. Trong Embedded: Uu tien static allocation\n");
    printf("   static uint8_t buffer[256];  // Thay vi malloc\n\n");

    printf("9. Dung volatile cho thanh ghi va bien chia se\n");
    printf("   volatile uint32_t *reg = (volatile uint32_t*)0x40000000;\n\n");

    printf("10. Code review va dung static analysis tools\n");
    printf("    (cppcheck, PC-lint, Coverity...)\n");
}


/*
 * =============================================================================
 * BANG TOM TAT CAC LOI
 * =============================================================================
 *
 * | STT | Loi                    | Nguyen nhan                | Phong tranh           |
 * |-----|------------------------|----------------------------|-----------------------|
 * | 1   | Uninitialized pointer  | Khong khoi tao             | p = NULL              |
 * | 2   | Dangling pointer       | free() hoac out of scope   | p = NULL sau free     |
 * | 3   | Memory leak            | Khong free()               | Moi malloc co free    |
 * | 4   | Buffer overflow        | Ghi ngoai mang             | Kiem tra bounds       |
 * | 5   | NULL dereference       | Truy cap con tro NULL      | Kiem tra truoc        |
 * | 6   | Double free            | free() 2 lan               | p = NULL sau free     |
 * | 7   | Misaligned pointer     | Dia chi khong can chinh    | Dung memcpy           |
 * | 8   | Wrong pointer type     | Ep kieu sai                | Can than khi cast     |
 * | 9   | Stack pointer in async | Bien cuc bo trong callback | Dung static/global    |
 *
 * =============================================================================
 */


int main() {
    printf("*************************************************************\n");
    printf("*          BAI 15: CAC LOI THUONG GAP VOI CON TRO            *\n");
    printf("*************************************************************\n");

    demo_uninitialized_pointer();
    demo_dangling_pointer();
    demo_memory_leak();
    demo_buffer_overflow();
    demo_null_dereference();
    demo_double_free();
    demo_misaligned_pointer();
    demo_wrong_pointer_type();
    demo_async_pointer();
    demo_best_practices();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. LUON khoi tao con tro = NULL\n");
    printf("2. LUON kiem tra NULL truoc khi dereference\n");
    printf("3. LUON gan NULL sau khi free\n");
    printf("4. Kiem tra bounds khi truy cap mang\n");
    printf("5. Dung const, volatile dung muc dich\n");
    printf("6. Trong Embedded: Uu tien static allocation\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai15_Cac_Loi_Thuong_Gap.c -o Bai15.exe
 *    Bai15.exe
 *
 * Linux/Mac:
 *    gcc Bai15_Cac_Loi_Thuong_Gap.c -o Bai15
 *    ./Bai15
 *
 * =============================================================================
 */
