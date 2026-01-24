/*
 * =============================================================================
 *                 BAI 5: SO HOC CON TRO (POINTER ARITHMETIC)
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu cac phep toan hop le tren con tro
 * - Hieu cach C tinh toan khi tang/giam con tro
 * - Ung dung so hoc con tro trong duyet mang, buffer
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdint.h>

/*
 * =============================================================================
 * PHAN 1: CAC PHEP TOAN HOP LE TREN CON TRO
 * =============================================================================
 *
 * Con tro HO TRO cac phep toan sau:
 *
 * 1. CONG/TRU voi so nguyen:  p + n,  p - n,  p++,  p--,  ++p,  --p
 * 2. TRU 2 con tro:           p2 - p1  (tra ve so phan tu giua 2 vi tri)
 * 3. SO SANH 2 con tro:       p1 == p2, p1 != p2, p1 < p2, p1 > p2, ...
 *
 * Con tro KHONG HO TRO:
 * - Cong 2 con tro:           p1 + p2   (SAI!)
 * - Nhan/chia con tro:        p * 2, p / 2   (SAI!)
 *
 * =============================================================================
 */


/*
 * =============================================================================
 * PHAN 2: TANG/GIAM CON TRO
 * =============================================================================
 *
 * DIEU QUAN TRONG:
 *
 * Khi tang con tro len 1 (p++), dia chi KHONG tang 1 byte
 * Ma tang bang KICH THUOC cua kieu du lieu ma con tro tro toi!
 *
 *    int *p;      p++ -> dia chi tang 4 bytes (sizeof(int))
 *    char *p;     p++ -> dia chi tang 1 byte  (sizeof(char))
 *    double *p;   p++ -> dia chi tang 8 bytes (sizeof(double))
 *
 * Cong thuc:
 *    Dia chi moi = Dia chi cu + n * sizeof(kieu_du_lieu)
 *
 * =============================================================================
 */


void demo_pointer_increment() {
    printf("\n=== TANG CON TRO (p++) ===\n");

    int arr_int[] = {10, 20, 30, 40, 50};
    char arr_char[] = {'A', 'B', 'C', 'D', 'E'};
    double arr_double[] = {1.1, 2.2, 3.3, 4.4, 5.5};

    int *pi = arr_int;
    char *pc = arr_char;
    double *pd = arr_double;

    printf("Ban dau:\n");
    printf("  pi = %p, *pi = %d\n", (void*)pi, *pi);
    printf("  pc = %p, *pc = %c\n", (void*)pc, *pc);
    printf("  pd = %p, *pd = %.1f\n", (void*)pd, *pd);

    /* Tang con tro */
    pi++;
    pc++;
    pd++;

    printf("\nSau khi tang (p++):\n");
    printf("  pi = %p, *pi = %d  (tang %zu bytes)\n", (void*)pi, *pi, sizeof(int));
    printf("  pc = %p, *pc = %c  (tang %zu byte)\n", (void*)pc, *pc, sizeof(char));
    printf("  pd = %p, *pd = %.1f  (tang %zu bytes)\n", (void*)pd, *pd, sizeof(double));
}


void demo_pointer_add_n() {
    printf("\n=== CONG CON TRO VOI SO NGUYEN (p + n) ===\n");

    int arr[] = {100, 200, 300, 400, 500};
    int *p = arr;

    printf("Mang: ");
    for (int i = 0; i < 5; i++) printf("%d ", arr[i]);
    printf("\n");

    printf("p = arr (tro toi phan tu dau)\n\n");

    for (int i = 0; i < 5; i++) {
        printf("  p + %d = %p, *(p + %d) = %d\n", i, (void*)(p + i), i, *(p + i));
    }

    printf("\nCong thuc: &arr[i] = arr + i = p + i\n");
    printf("           arr[i] = *(arr + i) = *(p + i)\n");
}


/*
 * =============================================================================
 * PHAN 3: TRU 2 CON TRO
 * =============================================================================
 *
 * Khi tru 2 con tro CUNG KIEU, ket qua la SO PHAN TU giua chung
 * (khong phai so bytes!)
 *
 * Chi hop le khi 2 con tro cung tro toi CUNG MANG hoac VUNG NHO
 *
 * =============================================================================
 */


void demo_pointer_subtraction() {
    printf("\n=== TRU 2 CON TRO (p2 - p1) ===\n");

    int arr[] = {10, 20, 30, 40, 50, 60, 70, 80};
    int *p1 = &arr[1];      /* Tro toi arr[1] */
    int *p2 = &arr[6];      /* Tro toi arr[6] */

    printf("Mang: ");
    for (int i = 0; i < 8; i++) printf("%d ", arr[i]);
    printf("\n\n");

    printf("p1 tro toi arr[1] = %d, dia chi = %p\n", *p1, (void*)p1);
    printf("p2 tro toi arr[6] = %d, dia chi = %p\n", *p2, (void*)p2);

    printf("\np2 - p1 = %ld (so phan tu giua p1 va p2)\n", (long)(p2 - p1));

    /*
     * p2 - p1 = 5 (vi co 5 phan tu tu arr[1] den arr[6], khong tinh arr[6])
     * Tuong duong: 6 - 1 = 5
     */

    printf("\nKhoang cach bytes thuc te: %ld bytes\n",
           (long)((char*)p2 - (char*)p1));
    printf("= %ld * sizeof(int) = %ld * %zu\n",
           (long)(p2 - p1), (long)(p2 - p1), sizeof(int));
}


/*
 * =============================================================================
 * PHAN 4: SO SANH 2 CON TRO
 * =============================================================================
 *
 * Co the so sanh 2 con tro bang cac toan tu: ==, !=, <, >, <=, >=
 *
 * Chi co y nghia khi 2 con tro cung tro toi CUNG MANG hoac VUNG NHO
 *
 * Ung dung: kiem tra vi tri, kiem tra ket thuc mang...
 *
 * =============================================================================
 */


void demo_pointer_comparison() {
    printf("\n=== SO SANH 2 CON TRO ===\n");

    int arr[] = {10, 20, 30, 40, 50};
    int *start = arr;
    int *end = arr + 5;     /* Tro toi vi tri SAU phan tu cuoi */
    int *mid = arr + 2;

    printf("start tro toi arr[0], dia chi = %p\n", (void*)start);
    printf("mid tro toi arr[2], dia chi = %p\n", (void*)mid);
    printf("end tro toi arr[5] (ngoai mang), dia chi = %p\n", (void*)end);

    printf("\nCac phep so sanh:\n");
    printf("  start < mid  ? %s\n", (start < mid) ? "DUNG" : "SAI");
    printf("  mid < end    ? %s\n", (mid < end) ? "DUNG" : "SAI");
    printf("  start == arr ? %s\n", (start == arr) ? "DUNG" : "SAI");
    printf("  start != end ? %s\n", (start != end) ? "DUNG" : "SAI");

    /* Ung dung: duyet mang voi dieu kien dung */
    printf("\nDuyet mang dung so sanh con tro:\n");
    int *p = start;
    printf("  ");
    while (p < end) {
        printf("%d ", *p);
        p++;
    }
    printf("\n");
}


/*
 * =============================================================================
 * PHAN 5: CAC HINH THUC TANG/GIAM CON TRO
 * =============================================================================
 *
 * Co nhieu cach tang/giam con tro, moi cach co y nghia khac nhau:
 *
 *    *p++     =  *(p++)   : Lay gia tri tai p, ROI tang p
 *    *++p     =  *(++p)   : Tang p TRUOC, roi lay gia tri
 *    ++*p     =  ++(*p)   : Tang GIA TRI tai p (khong tang p)
 *    (*p)++               : Lay gia tri tai p, roi tang GIA TRI do
 *
 * =============================================================================
 */


void demo_pointer_increment_forms() {
    printf("\n=== CAC HINH THUC TANG CON TRO ===\n");

    int arr[] = {10, 20, 30, 40, 50};
    int *p;

    /* *p++ : Lay gia tri, roi tang con tro */
    p = arr;
    printf("*p++ : Lay gia tri, ROI tang con tro\n");
    printf("  Truoc: p tro toi %d\n", *p);
    int val1 = *p++;
    printf("  val1 = *p++ = %d\n", val1);
    printf("  Sau:  p tro toi %d\n\n", *p);

    /* *++p : Tang con tro truoc, roi lay gia tri */
    p = arr;
    printf("*++p : Tang con tro TRUOC, roi lay gia tri\n");
    printf("  Truoc: p tro toi %d\n", *p);
    int val2 = *++p;
    printf("  val2 = *++p = %d\n", val2);
    printf("  Sau:  p tro toi %d\n\n", *p);

    /* ++*p : Tang gia tri tai p */
    p = arr;
    printf("++*p : Tang GIA TRI tai p (khong tang con tro)\n");
    printf("  Truoc: *p = %d\n", *p);
    int val3 = ++*p;
    printf("  val3 = ++*p = %d\n", val3);
    printf("  Sau:  *p = %d, arr[0] = %d (da bi thay doi!)\n\n", *p, arr[0]);

    /* Reset arr[0] */
    arr[0] = 10;

    /* (*p)++ : Lay gia tri, roi tang gia tri do */
    p = arr;
    printf("(*p)++ : Lay gia tri, roi tang GIA TRI do\n");
    printf("  Truoc: *p = %d\n", *p);
    int val4 = (*p)++;
    printf("  val4 = (*p)++ = %d\n", val4);
    printf("  Sau:  *p = %d, arr[0] = %d (da bi thay doi!)\n", *p, arr[0]);
}


/*
 * =============================================================================
 * PHAN 6: UNG DUNG SO HOC CON TRO
 * =============================================================================
 */


/* Copy mang dung so hoc con tro */
void array_copy(int *dest, const int *src, int size) {
    while (size--) {
        *dest++ = *src++;
    }
}


/* Tim phan tu trong mang, tra ve con tro toi phan tu */
int* array_find(int *arr, int size, int value) {
    int *end = arr + size;

    while (arr < end) {
        if (*arr == value) {
            return arr;
        }
        arr++;
    }
    return NULL;    /* Khong tim thay */
}


/* Tinh trung binh mang */
double array_average(const int *arr, int size) {
    const int *end = arr + size;
    int sum = 0;

    while (arr < end) {
        sum += *arr++;
    }

    return (double)sum / size;
}


void demo_pointer_arithmetic_applications() {
    printf("\n=== UNG DUNG SO HOC CON TRO ===\n");

    int src[] = {1, 2, 3, 4, 5};
    int dest[5];
    int size = sizeof(src) / sizeof(src[0]);

    /* Copy mang */
    array_copy(dest, src, size);
    printf("Copy mang:\n  src:  ");
    for (int i = 0; i < size; i++) printf("%d ", src[i]);
    printf("\n  dest: ");
    for (int i = 0; i < size; i++) printf("%d ", dest[i]);
    printf("\n");

    /* Tim phan tu */
    int *found = array_find(src, size, 3);
    if (found) {
        printf("\nTim 3: tim thay tai chi so %ld\n", (long)(found - src));
    }

    found = array_find(src, size, 99);
    if (!found) {
        printf("Tim 99: khong tim thay\n");
    }

    /* Tinh trung binh */
    printf("\nTrung binh: %.2f\n", array_average(src, size));
}


/*
 * =============================================================================
 * PHAN 7: UNG DUNG TRONG EMBEDDED - XU LY BUFFER
 * =============================================================================
 */


/* Mo phong doc du lieu vao buffer vong (circular buffer concept) */
void demo_embedded_buffer_processing() {
    printf("\n=== EMBEDDED: XU LY BUFFER ===\n");

    uint8_t rx_buffer[16] = {
        0xAA, 0x55, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
        0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0xBB
    };

    uint8_t *start = rx_buffer;
    uint8_t *end = rx_buffer + sizeof(rx_buffer);
    uint8_t *ptr = start;

    printf("Buffer data:\n");
    while (ptr < end) {
        printf("0x%02X ", *ptr++);
        if ((ptr - start) % 8 == 0) printf("\n");
    }

    /* Tim header 0xAA 0x55 */
    ptr = start;
    while (ptr < end - 1) {
        if (*ptr == 0xAA && *(ptr + 1) == 0x55) {
            printf("\nTim thay header tai offset: %ld\n", (long)(ptr - start));
            break;
        }
        ptr++;
    }

    /* Doc payload (gia su 12 bytes sau header) */
    uint8_t *payload = start + 2;   /* Bo qua header */
    uint8_t *payload_end = payload + 12;

    printf("Payload: ");
    while (payload < payload_end) {
        printf("0x%02X ", *payload++);
    }
    printf("\n");
}


/*
 * =============================================================================
 * PHAN 8: LUU Y VA LOI THUONG GAP
 * =============================================================================
 *
 * 1. Chi tru 2 con tro CUNG KIEU va CUNG MANG
 * 2. Khong cong 2 con tro
 * 3. Can than khi tang/giam con tro - tranh vuot qua vung nho hop le
 * 4. Con tro NULL + n van la gia tri khong hop le
 *
 * =============================================================================
 */


void demo_common_mistakes() {
    printf("\n=== LUU Y VA LOI THUONG GAP ===\n");

    int arr[5] = {1, 2, 3, 4, 5};
    int *p = arr;

    /* 1. Truy cap ngoai mang (NGUY HIEM!) */
    printf("1. Truy cap ngoai mang - NGUY HIEM!\n");
    printf("   arr co 5 phan tu (index 0-4)\n");
    printf("   p + 5 tro ra ngoai mang\n");
    printf("   *(p + 5) = ??? (gia tri rac, undefined behavior)\n\n");

    /* 2. Tang qua nhieu */
    printf("2. Tang con tro qua nhieu\n");
    int *q = arr;
    for (int i = 0; i < 5; i++) q++;    /* q bay gio tro ra ngoai mang */
    printf("   Sau 5 lan q++, q tro ra ngoai mang\n");
    printf("   *q = ??? (nguy hiem!)\n\n");

    /* 3. So sanh con tro khac mang (khong co y nghia) */
    int other[3] = {10, 20, 30};
    printf("3. So sanh con tro khac mang\n");
    printf("   arr va other la 2 mang khac nhau\n");
    printf("   So sanh &arr[0] voi &other[0] khong co y nghia thuc te\n");
}


int main() {
    printf("*************************************************************\n");
    printf("*          BAI 5: SO HOC CON TRO (POINTER ARITHMETIC)       *\n");
    printf("*************************************************************\n");

    demo_pointer_increment();
    demo_pointer_add_n();
    demo_pointer_subtraction();
    demo_pointer_comparison();
    demo_pointer_increment_forms();
    demo_pointer_arithmetic_applications();
    demo_embedded_buffer_processing();
    demo_common_mistakes();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. p++ tang dia chi bang sizeof(kieu_du_lieu)\n");
    printf("2. p + n = dia chi + n * sizeof(kieu_du_lieu)\n");
    printf("3. p2 - p1 = so phan tu (khong phai so bytes)\n");
    printf("4. So sanh con tro chi co y nghia trong cung mang\n");
    printf("5. *p++ khac ++*p khac *++p\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai05_So_Hoc_Con_Tro.c -o Bai05.exe
 *    Bai05.exe
 *
 * Linux/Mac:
 *    gcc Bai05_So_Hoc_Con_Tro.c -o Bai05
 *    ./Bai05
 *
 * =============================================================================
 */
