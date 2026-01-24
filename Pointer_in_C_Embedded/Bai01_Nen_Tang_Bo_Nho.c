/*
 * =============================================================================
 *                          BAI 1: NEN TANG - BO NHO VA DIA CHI
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu cach bo nho hoat dong trong C
 * - Hieu cac vung nho: Stack, Heap, Data, Code
 * - Hieu khai niem dia chi bo nho
 * - Biet cach xem dia chi cua bien
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * =============================================================================
 * PHAN 1: CAU TRUC BO NHO TRONG C
 * =============================================================================
 *
 * Khi chuong trinh C chay, bo nho duoc chia thanh 4 vung chinh:
 *
 *    +---------------------------+  Dia chi cao (VD: 0xFFFFFFFF)
 *    |         STACK             |  <- Bien cuc bo, tham so ham
 *    |    (Tang dan xuong)       |     Tu dong giai phong khi ra khoi ham
 *    +---------------------------+
 *    |           |               |
 *    |           v               |
 *    |        (trong)            |
 *    |           ^               |
 *    |           |               |
 *    +---------------------------+
 *    |          HEAP             |  <- malloc(), calloc(), free()
 *    |     (Tang dan len)        |     Phai tu giai phong
 *    +---------------------------+
 *    |    BSS (Uninitialized)    |  <- Bien toan cuc CHUA khoi tao
 *    +---------------------------+
 *    |    DATA (Initialized)     |  <- Bien toan cuc DA khoi tao
 *    +---------------------------+
 *    |         CODE/TEXT         |  <- Ma lenh chuong trinh
 *    +---------------------------+  Dia chi thap (VD: 0x00000000)
 *
 * =============================================================================
 */

/* Bien toan cuc DA khoi tao -> nam trong vung DATA */
int global_initialized = 100;

/* Bien toan cuc CHUA khoi tao -> nam trong vung BSS */
int global_uninitialized;

/* Hang so -> nam trong vung CODE hoac DATA (read-only) */
const int CONSTANT_VALUE = 999;


/*
 * =============================================================================
 * PHAN 2: DIA CHI BO NHO LA GI?
 * =============================================================================
 *
 * - Moi byte trong RAM deu co mot "dia chi" duy nhat
 * - Dia chi la mot so nguyen (thuong bieu dien dang hex: 0x...)
 * - Tren he thong 32-bit: dia chi la 4 bytes (0x00000000 -> 0xFFFFFFFF)
 * - Tren he thong 64-bit: dia chi la 8 bytes
 *
 * Vi du:
 *    Dia chi     |  Gia tri
 *    ------------|----------
 *    0x1000      |  0x41      (byte dau tien cua bien)
 *    0x1001      |  0x42
 *    0x1002      |  0x43
 *    0x1003      |  0x44
 *
 * Toan tu & (address-of): Lay dia chi cua bien
 *    int x = 10;
 *    printf("%p", &x);   // In ra dia chi cua x
 *
 * =============================================================================
 */


/*
 * =============================================================================
 * PHAN 3: KICH THUOC CAC KIEU DU LIEU
 * =============================================================================
 *
 * Moi kieu du lieu chiem so byte khac nhau:
 *
 *    Kieu          |  Kich thuoc (bytes)  |  Pham vi
 *    --------------|---------------------|---------------------------
 *    char          |  1                  |  -128 -> 127
 *    short         |  2                  |  -32768 -> 32767
 *    int           |  4                  |  ~ -2 ty -> 2 ty
 *    long          |  4 hoac 8           |  (tuy he thong)
 *    float         |  4                  |  so thuc 32-bit
 *    double        |  8                  |  so thuc 64-bit
 *    pointer       |  4 hoac 8           |  (tuy he thong 32/64 bit)
 *
 * Trong Embedded, thuong dung cac kieu co kich thuoc co dinh:
 *    uint8_t   =  1 byte  (unsigned)
 *    int8_t    =  1 byte  (signed)
 *    uint16_t  =  2 bytes
 *    int16_t   =  2 bytes
 *    uint32_t  =  4 bytes
 *    int32_t   =  4 bytes
 *
 * =============================================================================
 */


void demo_stack_variables() {
    /*
     * Bien cuc bo nam tren STACK
     * Duoc cap phat khi ham duoc goi
     * Tu dong giai phong khi ham ket thuc
     */
    int local_var = 42;
    char local_char = 'A';
    float local_float = 3.14;

    printf("\n=== BIEN CUC BO (STACK) ===\n");
    printf("local_var   : gia tri = %d, dia chi = %p\n", local_var, (void*)&local_var);
    printf("local_char  : gia tri = %c, dia chi = %p\n", local_char, (void*)&local_char);
    printf("local_float : gia tri = %.2f, dia chi = %p\n", local_float, (void*)&local_float);

    /*
     * Quan sat: Dia chi cua cac bien stack thuong GIAM dan
     * Vi Stack tang tu dia chi cao xuong dia chi thap
     */
}


void demo_heap_variables() {
    /*
     * Bien tren HEAP duoc cap phat bang malloc/calloc
     * PHAI tu giai phong bang free()
     * Neu khong -> Memory Leak!
     */
    int *heap_var = (int*)malloc(sizeof(int));

    if (heap_var == NULL) {
        printf("Loi: Khong the cap phat bo nho!\n");
        return;
    }

    *heap_var = 999;

    printf("\n=== BIEN DONG (HEAP) ===\n");
    printf("heap_var    : gia tri = %d, dia chi = %p\n", *heap_var, (void*)heap_var);

    /* QUAN TRONG: Phai giai phong bo nho! */
    free(heap_var);
    heap_var = NULL;  /* Gan NULL de tranh Dangling Pointer */
}


void demo_global_variables() {
    printf("\n=== BIEN TOAN CUC ===\n");
    printf("global_initialized   : gia tri = %d, dia chi = %p (vung DATA)\n",
           global_initialized, (void*)&global_initialized);
    printf("global_uninitialized : gia tri = %d, dia chi = %p (vung BSS)\n",
           global_uninitialized, (void*)&global_uninitialized);
    printf("CONSTANT_VALUE       : gia tri = %d, dia chi = %p (vung CODE/DATA)\n",
           CONSTANT_VALUE, (void*)&CONSTANT_VALUE);
}


void demo_size_of_types() {
    printf("\n=== KICH THUOC CAC KIEU DU LIEU ===\n");
    printf("sizeof(char)    = %zu bytes\n", sizeof(char));
    printf("sizeof(short)   = %zu bytes\n", sizeof(short));
    printf("sizeof(int)     = %zu bytes\n", sizeof(int));
    printf("sizeof(long)    = %zu bytes\n", sizeof(long));
    printf("sizeof(float)   = %zu bytes\n", sizeof(float));
    printf("sizeof(double)  = %zu bytes\n", sizeof(double));
    printf("sizeof(void*)   = %zu bytes (kich thuoc con tro)\n", sizeof(void*));
}


void demo_address_layout() {
    /*
     * Demo cach cac bien duoc sap xep trong bo nho
     */
    int a = 1;
    int b = 2;
    int c = 3;

    printf("\n=== BO TRI DIA CHI TREN STACK ===\n");
    printf("Bien 'a': dia chi = %p\n", (void*)&a);
    printf("Bien 'b': dia chi = %p\n", (void*)&b);
    printf("Bien 'c': dia chi = %p\n", (void*)&c);
    printf("\nKhoang cach a -> b: %ld bytes\n", (long)((char*)&a - (char*)&b));
    printf("Khoang cach b -> c: %ld bytes\n", (long)((char*)&b - (char*)&c));

    /*
     * Ghi chu: Tren Stack, bien khai bao sau thuong co dia chi THAP hon
     * (vi Stack tang tu tren xuong duoi)
     */
}


void demo_array_memory() {
    /*
     * Mang duoc luu lien tuc trong bo nho
     */
    int arr[5] = {10, 20, 30, 40, 50};

    printf("\n=== BO NHO CUA MANG ===\n");
    printf("Dia chi mang arr: %p\n", (void*)arr);
    printf("Dia chi &arr[0] : %p  (giong voi arr)\n", (void*)&arr[0]);
    printf("\nChi tiet tung phan tu:\n");

    for (int i = 0; i < 5; i++) {
        printf("  arr[%d] = %2d, dia chi = %p\n", i, arr[i], (void*)&arr[i]);
    }

    printf("\nKhoang cach giua cac phan tu: %zu bytes (= sizeof(int))\n",
           sizeof(int));
}


/*
 * =============================================================================
 * PHAN 4: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Khai bao 3 bien kieu khac nhau (int, char, double)
 *        In ra dia chi va kich thuoc cua tung bien
 *
 * Bai 2: Khai bao mot mang 10 phan tu kieu int
 *        In ra dia chi cua phan tu dau va phan tu cuoi
 *        Tinh khoang cach giua chung
 *
 * Bai 3: Cap phat dong mot mang 5 phan tu kieu float
 *        Gan gia tri va in ra
 *        Giai phong bo nho dung cach
 *
 * =============================================================================
 */


int main() {
    printf("*************************************************************\n");
    printf("*        BAI 1: NEN TANG - BO NHO VA DIA CHI                *\n");
    printf("*************************************************************\n");

    /* Chay cac demo */
    demo_size_of_types();
    demo_global_variables();
    demo_stack_variables();
    demo_heap_variables();
    demo_address_layout();
    demo_array_memory();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. Moi bien deu co dia chi rieng trong bo nho\n");
    printf("2. Dung toan tu & de lay dia chi cua bien\n");
    printf("3. Stack: bien cuc bo, tu dong giai phong\n");
    printf("4. Heap: cap phat dong, phai tu giai phong\n");
    printf("5. Hieu bo nho la nen tang de hieu con tro!\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai01_Nen_Tang_Bo_Nho.c -o Bai01.exe
 *    Bai01.exe
 *
 * Linux/Mac:
 *    gcc Bai01_Nen_Tang_Bo_Nho.c -o Bai01
 *    ./Bai01
 *
 * =============================================================================
 */
