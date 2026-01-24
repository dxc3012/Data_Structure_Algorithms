/*
 * =============================================================================
 *                        BAI 8: CON TRO VOID (VOID POINTER)
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu con tro void la gi va tai sao can no
 * - Biet cach ep kieu (casting) con tro void
 * - Ung dung: ham tong quat, callback, bo nho
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * =============================================================================
 * PHAN 1: CON TRO VOID LA GI?
 * =============================================================================
 *
 * void* la con tro "tong quat" (generic pointer):
 * - Co the tro toi BAT KY kieu du lieu nao
 * - KHONG co kieu cu the -> KHONG the dereference truc tiep
 * - Phai ep kieu (cast) truoc khi dereference
 *
 * Tai sao can void*?
 * - Viet ham tong quat cho nhieu kieu du lieu
 * - malloc() tra ve void* vi khong biet nguoi dung can kieu gi
 * - Callback functions
 *
 * =============================================================================
 */


void demo_void_pointer_basic() {
    printf("\n=== CON TRO VOID CO BAN ===\n");

    int i = 42;
    float f = 3.14f;
    char c = 'A';

    void *ptr;  /* Con tro void, co the tro toi bat ky kieu nao */

    /* Tro toi int */
    ptr = &i;
    printf("ptr tro toi int: %d\n", *(int*)ptr);  /* Ep kieu truoc khi dereference */

    /* Tro toi float */
    ptr = &f;
    printf("ptr tro toi float: %.2f\n", *(float*)ptr);

    /* Tro toi char */
    ptr = &c;
    printf("ptr tro toi char: %c\n", *(char*)ptr);

    /*
     * LOI: Khong the dereference truc tiep
     * printf("%d", *ptr);  // LOI BIEN DICH!
     */
    printf("\nLuu y: Phai ep kieu truoc khi dereference void*\n");
}


/*
 * =============================================================================
 * PHAN 2: TAI SAO MALLOC TRA VE VOID*?
 * =============================================================================
 *
 * void* malloc(size_t size);
 *
 * malloc khong biet nguoi dung muon cap phat kieu gi
 * => Tra ve void* de nguoi dung tu ep kieu
 *
 * Trong C, void* tu dong chuyen doi sang kieu con tro khac
 * (trong C++, phai ep kieu tuong minh)
 *
 * =============================================================================
 */


void demo_malloc_void() {
    printf("\n=== MALLOC TRA VE VOID* ===\n");

    /* malloc tra ve void*, tu dong convert sang int* */
    int *arr_int = malloc(5 * sizeof(int));

    /* Hoac ep kieu tuong minh (C++ yeu cau) */
    float *arr_float = (float*)malloc(5 * sizeof(float));

    if (arr_int && arr_float) {
        for (int i = 0; i < 5; i++) {
            arr_int[i] = i * 10;
            arr_float[i] = i * 1.5f;
        }

        printf("arr_int: ");
        for (int i = 0; i < 5; i++) printf("%d ", arr_int[i]);
        printf("\n");

        printf("arr_float: ");
        for (int i = 0; i < 5; i++) printf("%.1f ", arr_float[i]);
        printf("\n");

        free(arr_int);
        free(arr_float);
    }
}


/*
 * =============================================================================
 * PHAN 3: HAM TONG QUAT VOI VOID*
 * =============================================================================
 *
 * void* cho phep viet ham lam viec voi nhieu kieu du lieu
 *
 * =============================================================================
 */


/* Ham swap tong quat - swap 2 vung nho bat ky */
void generic_swap(void *a, void *b, size_t size) {
    unsigned char *pa = (unsigned char*)a;
    unsigned char *pb = (unsigned char*)b;
    unsigned char temp;

    for (size_t i = 0; i < size; i++) {
        temp = pa[i];
        pa[i] = pb[i];
        pb[i] = temp;
    }
}


/* Ham copy vung nho (tuong tu memcpy) */
void* generic_copy(void *dest, const void *src, size_t size) {
    unsigned char *d = (unsigned char*)dest;
    const unsigned char *s = (const unsigned char*)src;

    for (size_t i = 0; i < size; i++) {
        d[i] = s[i];
    }
    return dest;
}


/* Ham in mang tong quat */
void print_array_generic(const void *arr, size_t count, size_t elem_size,
                         void (*print_func)(const void*)) {
    const unsigned char *p = (const unsigned char*)arr;

    for (size_t i = 0; i < count; i++) {
        print_func(p + i * elem_size);
        printf(" ");
    }
    printf("\n");
}


/* Cac ham in chuyen biet */
void print_int(const void *elem) {
    printf("%d", *(const int*)elem);
}

void print_float(const void *elem) {
    printf("%.2f", *(const float*)elem);
}

void print_char(const void *elem) {
    printf("%c", *(const char*)elem);
}


void demo_generic_functions() {
    printf("\n=== HAM TONG QUAT VOI VOID* ===\n");

    /* Swap int */
    int a = 10, b = 20;
    printf("Truoc swap: a = %d, b = %d\n", a, b);
    generic_swap(&a, &b, sizeof(int));
    printf("Sau swap:   a = %d, b = %d\n", a, b);

    /* Swap float */
    float x = 1.5f, y = 2.5f;
    printf("\nTruoc swap: x = %.1f, y = %.1f\n", x, y);
    generic_swap(&x, &y, sizeof(float));
    printf("Sau swap:   x = %.1f, y = %.1f\n", x, y);

    /* Swap struct */
    struct Point { int x, y; } p1 = {1, 2}, p2 = {3, 4};
    printf("\nTruoc swap: p1 = (%d,%d), p2 = (%d,%d)\n", p1.x, p1.y, p2.x, p2.y);
    generic_swap(&p1, &p2, sizeof(struct Point));
    printf("Sau swap:   p1 = (%d,%d), p2 = (%d,%d)\n", p1.x, p1.y, p2.x, p2.y);

    /* In mang tong quat */
    printf("\nIn mang tong quat:\n");
    int arr_i[] = {1, 2, 3, 4, 5};
    float arr_f[] = {1.1f, 2.2f, 3.3f};
    char arr_c[] = {'A', 'B', 'C', 'D'};

    printf("  int:   ");
    print_array_generic(arr_i, 5, sizeof(int), print_int);
    printf("  float: ");
    print_array_generic(arr_f, 3, sizeof(float), print_float);
    printf("  char:  ");
    print_array_generic(arr_c, 4, sizeof(char), print_char);
}


/*
 * =============================================================================
 * PHAN 4: QSORT - VI DU DIEN HINH CUA VOID*
 * =============================================================================
 *
 * Ham qsort trong thu vien chuan:
 *
 * void qsort(void *base, size_t nmemb, size_t size,
 *            int (*compar)(const void *, const void *));
 *
 * - base: con tro toi mang can sap xep
 * - nmemb: so phan tu
 * - size: kich thuoc moi phan tu
 * - compar: ham so sanh 2 phan tu
 *
 * =============================================================================
 */


/* Ham so sanh cho int (tang dan) */
int compare_int_asc(const void *a, const void *b) {
    return (*(const int*)a - *(const int*)b);
}


/* Ham so sanh cho int (giam dan) */
int compare_int_desc(const void *a, const void *b) {
    return (*(const int*)b - *(const int*)a);
}


/* Ham so sanh cho chuoi */
int compare_string(const void *a, const void *b) {
    return strcmp(*(const char**)a, *(const char**)b);
}


/* Ham so sanh cho struct */
typedef struct {
    char name[20];
    int age;
} Person;

int compare_person_by_age(const void *a, const void *b) {
    const Person *pa = (const Person*)a;
    const Person *pb = (const Person*)b;
    return pa->age - pb->age;
}

int compare_person_by_name(const void *a, const void *b) {
    const Person *pa = (const Person*)a;
    const Person *pb = (const Person*)b;
    return strcmp(pa->name, pb->name);
}


void demo_qsort() {
    printf("\n=== QSORT - UNG DUNG VOID* ===\n");

    /* Sap xep mang int */
    int numbers[] = {64, 25, 12, 22, 11, 90, 42};
    int n = sizeof(numbers) / sizeof(numbers[0]);

    printf("Mang int ban dau: ");
    for (int i = 0; i < n; i++) printf("%d ", numbers[i]);
    printf("\n");

    qsort(numbers, n, sizeof(int), compare_int_asc);
    printf("Sau sap xep tang: ");
    for (int i = 0; i < n; i++) printf("%d ", numbers[i]);
    printf("\n");

    qsort(numbers, n, sizeof(int), compare_int_desc);
    printf("Sau sap xep giam: ");
    for (int i = 0; i < n; i++) printf("%d ", numbers[i]);
    printf("\n");

    /* Sap xep mang chuoi */
    const char *names[] = {"Charlie", "Alice", "Bob", "David"};
    int name_count = sizeof(names) / sizeof(names[0]);

    printf("\nMang chuoi ban dau: ");
    for (int i = 0; i < name_count; i++) printf("%s ", names[i]);
    printf("\n");

    qsort(names, name_count, sizeof(char*), compare_string);
    printf("Sau sap xep:        ");
    for (int i = 0; i < name_count; i++) printf("%s ", names[i]);
    printf("\n");

    /* Sap xep mang struct */
    Person people[] = {
        {"Charlie", 30},
        {"Alice", 25},
        {"Bob", 35},
        {"David", 28}
    };
    int people_count = sizeof(people) / sizeof(people[0]);

    printf("\nMang struct ban dau:\n");
    for (int i = 0; i < people_count; i++)
        printf("  %s, %d tuoi\n", people[i].name, people[i].age);

    qsort(people, people_count, sizeof(Person), compare_person_by_age);
    printf("Sau sap xep theo tuoi:\n");
    for (int i = 0; i < people_count; i++)
        printf("  %s, %d tuoi\n", people[i].name, people[i].age);
}


/*
 * =============================================================================
 * PHAN 5: SO SANH VOID* VOI CON TRO KIEU CU THE
 * =============================================================================
 *
 * | Dac diem           | void*               | int*, char*, ...    |
 * |--------------------|---------------------|---------------------|
 * | Kieu               | Khong xac dinh      | Xac dinh            |
 * | Dereference        | Khong duoc          | Duoc                |
 * | Pointer arithmetic | Khong duoc (C)      | Duoc                |
 * | Ep kieu            | Can ep kieu         | Tu dong             |
 * | An toan kieu       | Khong               | Co                  |
 *
 * =============================================================================
 */


void demo_void_vs_typed() {
    printf("\n=== SO SANH VOID* VA CON TRO CO KIEU ===\n");

    int arr[] = {10, 20, 30, 40, 50};

    int *pi = arr;
    void *pv = arr;

    printf("Con tro int*:\n");
    printf("  *pi = %d\n", *pi);
    printf("  pi + 1 = %p, *(pi+1) = %d\n", (void*)(pi+1), *(pi+1));

    printf("\nCon tro void*:\n");
    printf("  *(int*)pv = %d\n", *(int*)pv);
    /* pv + 1: trong C chuan, khong xac dinh (GCC cho phep, tinh 1 byte) */
    printf("  Khong nen dung pointer arithmetic voi void*\n");

    /* Cach dung dung: ep kieu truoc */
    int *temp = (int*)pv;
    printf("  Cach dung: ep kieu truoc, roi dung pointer arithmetic\n");
    printf("  ((int*)pv + 1) = %p, *((int*)pv+1) = %d\n",
           (void*)((int*)pv+1), *((int*)pv+1));
}


/*
 * =============================================================================
 * PHAN 6: UNG DUNG TRONG EMBEDDED
 * =============================================================================
 */


/* Buffer chung cho nhieu kieu du lieu */
typedef struct {
    void *data;
    size_t elem_size;
    size_t count;
    size_t capacity;
} GenericBuffer;


GenericBuffer* buffer_create(size_t elem_size, size_t capacity) {
    GenericBuffer *buf = (GenericBuffer*)malloc(sizeof(GenericBuffer));
    if (!buf) return NULL;

    buf->data = malloc(elem_size * capacity);
    if (!buf->data) {
        free(buf);
        return NULL;
    }

    buf->elem_size = elem_size;
    buf->count = 0;
    buf->capacity = capacity;
    return buf;
}


int buffer_push(GenericBuffer *buf, const void *elem) {
    if (buf->count >= buf->capacity) return -1;

    unsigned char *dest = (unsigned char*)buf->data + buf->count * buf->elem_size;
    memcpy(dest, elem, buf->elem_size);
    buf->count++;
    return 0;
}


void* buffer_get(GenericBuffer *buf, size_t index) {
    if (index >= buf->count) return NULL;
    return (unsigned char*)buf->data + index * buf->elem_size;
}


void buffer_destroy(GenericBuffer *buf) {
    if (buf) {
        free(buf->data);
        free(buf);
    }
}


void demo_embedded_generic_buffer() {
    printf("\n=== EMBEDDED: GENERIC BUFFER ===\n");

    /* Tao buffer chua int */
    GenericBuffer *int_buf = buffer_create(sizeof(int), 10);
    if (int_buf) {
        int values[] = {100, 200, 300, 400, 500};
        for (int i = 0; i < 5; i++) {
            buffer_push(int_buf, &values[i]);
        }

        printf("Buffer int: ");
        for (size_t i = 0; i < int_buf->count; i++) {
            int *p = (int*)buffer_get(int_buf, i);
            printf("%d ", *p);
        }
        printf("\n");

        buffer_destroy(int_buf);
    }

    /* Tao buffer chua struct */
    typedef struct { int x, y; } Point;
    GenericBuffer *point_buf = buffer_create(sizeof(Point), 10);
    if (point_buf) {
        Point points[] = {{1,2}, {3,4}, {5,6}};
        for (int i = 0; i < 3; i++) {
            buffer_push(point_buf, &points[i]);
        }

        printf("Buffer Point: ");
        for (size_t i = 0; i < point_buf->count; i++) {
            Point *p = (Point*)buffer_get(point_buf, i);
            printf("(%d,%d) ", p->x, p->y);
        }
        printf("\n");

        buffer_destroy(point_buf);
    }
}


int main() {
    printf("*************************************************************\n");
    printf("*              BAI 8: CON TRO VOID (VOID POINTER)           *\n");
    printf("*************************************************************\n");

    demo_void_pointer_basic();
    demo_malloc_void();
    demo_generic_functions();
    demo_qsort();
    demo_void_vs_typed();
    demo_embedded_generic_buffer();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. void* la con tro tong quat, tro toi bat ky kieu nao\n");
    printf("2. KHONG the dereference void* truc tiep - phai ep kieu\n");
    printf("3. malloc() tra ve void*\n");
    printf("4. void* dung de viet ham tong quat (qsort, memcpy...)\n");
    printf("5. Mat tinh an toan kieu - can can than khi su dung\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai08_Con_Tro_Void.c -o Bai08.exe
 *    Bai08.exe
 *
 * Linux/Mac:
 *    gcc Bai08_Con_Tro_Void.c -o Bai08
 *    ./Bai08
 *
 * =============================================================================
 */
