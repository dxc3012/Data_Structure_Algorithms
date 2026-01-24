/*
 * =============================================================================
 *                      BAI 3: CON TRO VA MANG (ARRAY)
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu moi quan he mat thiet giua con tro va mang
 * - Biet cach truy cap mang bang con tro
 * - Hieu su khac biet giua ten mang va con tro
 * - Ung dung trong Embedded: xu ly buffer du lieu
 *
 * =============================================================================
 */

#include <stdio.h>

/*
 * =============================================================================
 * PHAN 1: MOI QUAN HE GIUA CON TRO VA MANG
 * =============================================================================
 *
 * DIEU QUAN TRONG CAN NHO:
 *
 * 1. Ten mang chinh la DIA CHI cua phan tu dau tien
 *        arr  tuong duong voi  &arr[0]
 *
 * 2. Mang duoc luu LIEN TUC trong bo nho
 *        arr[0], arr[1], arr[2]... nam lien ke nhau
 *
 * Minh hoa bo nho:
 *
 *    int arr[5] = {10, 20, 30, 40, 50};
 *
 *    +------+------+------+------+------+
 *    |  10  |  20  |  30  |  40  |  50  |
 *    +------+------+------+------+------+
 *    0x1000 0x1004 0x1008 0x100C 0x1010
 *       ^
 *       |
 *      arr (= &arr[0])
 *
 * =============================================================================
 */


void demo_array_is_pointer() {
    printf("\n=== TEN MANG LA DIA CHI PHAN TU DAU ===\n");

    int arr[5] = {10, 20, 30, 40, 50};

    printf("arr      = %p\n", (void*)arr);
    printf("&arr[0]  = %p\n", (void*)&arr[0]);
    printf("\nKiem tra: arr == &arr[0] ? %s\n",
           (arr == &arr[0]) ? "DUNG" : "SAI");

    /* Truy cap phan tu dau qua ten mang */
    printf("\narr[0] = %d\n", arr[0]);
    printf("*arr   = %d  (tuong duong arr[0])\n", *arr);
}


/*
 * =============================================================================
 * PHAN 2: TRUY CAP MANG BANG CON TRO
 * =============================================================================
 *
 * Co 2 cach truy cap phan tu mang:
 *
 * Cach 1: Dung chi so (index)
 *         arr[i]
 *
 * Cach 2: Dung con tro
 *         *(arr + i)
 *
 * HAI CACH NAY TUONG DUONG NHAU!
 *
 *    arr[i]  <==>  *(arr + i)
 *
 * =============================================================================
 */


void demo_access_array_with_pointer() {
    printf("\n=== TRUY CAP MANG BANG CON TRO ===\n");

    int arr[5] = {10, 20, 30, 40, 50};
    int *p = arr;   /* Con tro tro toi phan tu dau cua mang */

    printf("Truy cap bang chi so vs con tro:\n");
    for (int i = 0; i < 5; i++) {
        printf("  arr[%d] = %2d  |  *(arr + %d) = %2d  |  *(p + %d) = %2d  |  p[%d] = %2d\n",
               i, arr[i],
               i, *(arr + i),
               i, *(p + i),
               i, p[i]);
    }

    printf("\nTat ca 4 cach deu cho ket qua giong nhau!\n");

    /*
     * DIEU THU VI:
     * p[i] cung hop le! (du p la con tro, khong phai mang)
     * Vi trong C: p[i] duoc dich thanh *(p + i)
     *
     * Tham chi: i[arr] cung hop le va = arr[i]
     * Vi: arr[i] = *(arr + i) = *(i + arr) = i[arr]
     * (Nhung KHONG nen viet nhu vay, kho doc!)
     */
}


void demo_pointer_increment() {
    printf("\n=== DUYET MANG BANG CON TRO ===\n");

    int arr[5] = {10, 20, 30, 40, 50};
    int *p = arr;

    printf("Duyet mang bang tang con tro:\n");
    for (int i = 0; i < 5; i++) {
        printf("  p = %p, *p = %d\n", (void*)p, *p);
        p++;    /* Tang con tro len 1 phan tu (= 4 bytes voi int) */
    }

    /* Reset lai con tro */
    p = arr;

    printf("\nCach khac: dung p + i\n");
    for (int i = 0; i < 5; i++) {
        printf("  *(p + %d) = %d\n", i, *(p + i));
    }
}


/*
 * =============================================================================
 * PHAN 3: SU KHAC BIET GIUA TEN MANG VA CON TRO
 * =============================================================================
 *
 * Mac du arr va p trong vi du tren co ve giong nhau, NHUNG:
 *
 * | Dac diem              | Ten mang (arr)      | Con tro (p)         |
 * |-----------------------|---------------------|---------------------|
 * | Co the thay doi       | KHONG (hang so)     | CO                  |
 * | sizeof()              | Kich thuoc mang     | Kich thuoc con tro  |
 * | Ban chat              | Dia chi co dinh     | Bien chua dia chi   |
 *
 * =============================================================================
 */


void demo_difference_array_pointer() {
    printf("\n=== SU KHAC BIET GIUA TEN MANG VA CON TRO ===\n");

    int arr[5] = {10, 20, 30, 40, 50};
    int *p = arr;

    /* 1. sizeof() khac nhau */
    printf("1. sizeof() khac nhau:\n");
    printf("   sizeof(arr) = %zu bytes (= 5 * 4 = 20 bytes)\n", sizeof(arr));
    printf("   sizeof(p)   = %zu bytes (kich thuoc con tro)\n", sizeof(p));

    /* 2. Co the thay doi p, nhung KHONG the thay doi arr */
    printf("\n2. Con tro co the thay doi, ten mang thi khong:\n");
    p++;            /* Hop le: p bay gio tro toi arr[1] */
    printf("   Sau p++: p tro toi %d\n", *p);

    // arr++;       /* LOI! arr la hang so, khong the thay doi */
    // arr = p;     /* LOI! Khong the gan gia tri cho ten mang */

    printf("   arr++ va arr = p deu la LOI BIEN DICH!\n");

    /* 3. Tinh so phan tu mang */
    printf("\n3. Tinh so phan tu mang:\n");
    int num_elements = sizeof(arr) / sizeof(arr[0]);
    printf("   So phan tu = sizeof(arr)/sizeof(arr[0]) = %d\n", num_elements);
    printf("   (Cong thuc nay CHI DUNG voi mang, khong dung voi con tro!)\n");
}


/*
 * =============================================================================
 * PHAN 4: MANG TRONG HAM - TRUYEN BANG CON TRO
 * =============================================================================
 *
 * Khi truyen mang vao ham, thuc chat la truyen DIA CHI cua phan tu dau
 *
 * void func(int arr[])   <==>   void func(int *arr)
 *
 * HAI CACH KHAI BAO TUONG DUONG NHAU!
 *
 * Luu y: Trong ham, sizeof(arr) se la kich thuoc CON TRO, khong phai mang
 *        => Can truyen them so phan tu (size) vao ham
 *
 * =============================================================================
 */


/* Cach 1: Khai bao bang cu phap mang (thuc chat van la con tro) */
void print_array_v1(int arr[], int size) {
    printf("print_array_v1: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}


/* Cach 2: Khai bao bang con tro (tuong duong cach 1) */
void print_array_v2(int *arr, int size) {
    printf("print_array_v2: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}


/* Ham thay doi gia tri trong mang */
void double_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] *= 2;    /* Hoac: *(arr + i) *= 2 */
    }
}


void demo_array_in_function() {
    printf("\n=== TRUYEN MANG VAO HAM ===\n");

    int arr[5] = {1, 2, 3, 4, 5};

    print_array_v1(arr, 5);
    print_array_v2(arr, 5);

    printf("\nSau khi goi double_array():\n");
    double_array(arr, 5);
    print_array_v1(arr, 5);

    printf("\n=> Mang goc bi thay doi vi ham nhan dia chi (con tro)\n");
}


/*
 * =============================================================================
 * PHAN 5: MANG 2 CHIEU VA CON TRO
 * =============================================================================
 *
 * Mang 2 chieu thuc chat la mang 1 chieu cua cac mang 1 chieu
 *
 *    int matrix[2][3] = {{1,2,3}, {4,5,6}};
 *
 *    Bo nho:
 *    +---+---+---+---+---+---+
 *    | 1 | 2 | 3 | 4 | 5 | 6 |
 *    +---+---+---+---+---+---+
 *      ^           ^
 *      |           |
 *   matrix[0]   matrix[1]
 *
 * =============================================================================
 */


void demo_2d_array() {
    printf("\n=== MANG 2 CHIEU VA CON TRO ===\n");

    int matrix[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };

    printf("matrix         = %p (dia chi hang dau tien)\n", (void*)matrix);
    printf("matrix[0]      = %p (dia chi hang dau tien)\n", (void*)matrix[0]);
    printf("&matrix[0][0]  = %p (dia chi phan tu dau)\n", (void*)&matrix[0][0]);
    printf("\nmatrix[1]      = %p (dia chi hang thu hai)\n", (void*)matrix[1]);
    printf("&matrix[1][0]  = %p (dia chi phan tu dau hang 2)\n", (void*)&matrix[1][0]);

    /* Truy cap bang con tro */
    printf("\nTruy cap matrix[1][2] = %d\n", matrix[1][2]);
    printf("Bang con tro: *(*(matrix + 1) + 2) = %d\n", *(*(matrix + 1) + 2));
    printf("Bang dia chi lien tuc: *(&matrix[0][0] + 1*3 + 2) = %d\n",
           *(&matrix[0][0] + 1*3 + 2));
}


/*
 * =============================================================================
 * PHAN 6: UNG DUNG TRONG EMBEDDED - XU LY BUFFER
 * =============================================================================
 *
 * Trong Embedded, con tro va mang duoc dung de:
 * - Xu ly buffer du lieu tu UART, SPI, I2C
 * - Doc/ghi du lieu sensor
 * - Truyen/nhan du lieu
 *
 * =============================================================================
 */


/* Mo phong doc du lieu tu sensor */
void read_sensor_data(unsigned char *buffer, int size) {
    /* Gia lap du lieu sensor */
    for (int i = 0; i < size; i++) {
        buffer[i] = (unsigned char)(i * 10);
    }
}


/* Tinh tong gia tri buffer (vi du: checksum don gian) */
unsigned int calculate_checksum(unsigned char *data, int size) {
    unsigned int sum = 0;
    while (size--) {
        sum += *data++;     /* Cong gia tri, roi tang con tro */
    }
    return sum;
}


void demo_embedded_buffer() {
    printf("\n=== UNG DUNG EMBEDDED: XU LY BUFFER ===\n");

    unsigned char sensor_buffer[10];
    unsigned char *ptr = sensor_buffer;

    /* Doc du lieu */
    read_sensor_data(sensor_buffer, 10);

    /* In du lieu bang con tro */
    printf("Du lieu sensor:\n  ");
    for (int i = 0; i < 10; i++) {
        printf("0x%02X ", *ptr++);
    }
    printf("\n");

    /* Tinh checksum */
    unsigned int checksum = calculate_checksum(sensor_buffer, 10);
    printf("Checksum: 0x%04X\n", checksum);
}


/*
 * =============================================================================
 * PHAN 7: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Khai bao mang 10 so nguyen
 *        Dung con tro de gan gia tri tu 1 den 10
 *        In ra mang bang con tro
 *
 * Bai 2: Viet ham tim gia tri lon nhat trong mang
 *        int find_max(int *arr, int size);
 *
 * Bai 3: Viet ham dao nguoc mang tai cho
 *        void reverse_array(int *arr, int size);
 *
 * Bai 4: Viet ham copy mang
 *        void copy_array(int *src, int *dest, int size);
 *
 * =============================================================================
 */


/* Bai tap mau: Tim max */
int find_max(int *arr, int size) {
    int max = *arr;     /* Gia tri phan tu dau */

    for (int i = 1; i < size; i++) {
        if (*(arr + i) > max) {
            max = *(arr + i);
        }
    }
    return max;
}


/* Bai tap mau: Dao nguoc mang */
void reverse_array(int *arr, int size) {
    int *start = arr;
    int *end = arr + size - 1;
    int temp;

    while (start < end) {
        temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}


void demo_exercises() {
    printf("\n=== BAI TAP MAU ===\n");

    int arr[] = {3, 7, 1, 9, 4, 6, 8, 2, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Mang ban dau: ");
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");

    printf("Max = %d\n", find_max(arr, size));

    reverse_array(arr, size);
    printf("Sau khi dao nguoc: ");
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");
}


int main() {
    printf("*************************************************************\n");
    printf("*              BAI 3: CON TRO VA MANG (ARRAY)               *\n");
    printf("*************************************************************\n");

    demo_array_is_pointer();
    demo_access_array_with_pointer();
    demo_pointer_increment();
    demo_difference_array_pointer();
    demo_array_in_function();
    demo_2d_array();
    demo_embedded_buffer();
    demo_exercises();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. Ten mang = dia chi phan tu dau tien\n");
    printf("2. arr[i] tuong duong *(arr + i)\n");
    printf("3. Ten mang la hang so, con tro co the thay doi\n");
    printf("4. sizeof(mang) != sizeof(con_tro)\n");
    printf("5. Truyen mang vao ham = truyen dia chi (con tro)\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai03_Con_Tro_Va_Mang.c -o Bai03.exe
 *    Bai03.exe
 *
 * Linux/Mac:
 *    gcc Bai03_Con_Tro_Va_Mang.c -o Bai03
 *    ./Bai03
 *
 * =============================================================================
 */
