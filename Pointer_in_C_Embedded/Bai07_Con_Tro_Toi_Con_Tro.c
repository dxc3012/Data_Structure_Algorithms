/*
 * =============================================================================
 *              BAI 7: CON TRO TOI CON TRO (DOUBLE POINTER / POINTER TO POINTER)
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu khai niem con tro toi con tro (pointer to pointer)
 * - Biet cach khai bao va su dung double pointer
 * - Ung dung: thay doi con tro trong ham, mang 2 chieu dong
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * =============================================================================
 * PHAN 1: KHAI NIEM CON TRO TOI CON TRO
 * =============================================================================
 *
 * Con tro toi con tro la con tro luu DIA CHI cua mot CON TRO khac
 *
 *    int x = 42;
 *    int *p = &x;       // p la con tro tro toi x
 *    int **pp = &p;     // pp la con tro toi con tro, tro toi p
 *
 * Minh hoa bo nho:
 *
 *    +-------+          +-------+          +-------+
 *    |  42   |  <------ |0x1000 |  <------ |0x2000 |
 *    +-------+          +-------+          +-------+
 *     x (0x1000)        p (0x2000)        pp (0x3000)
 *
 *    x   = 42           (gia tri)
 *    p   = 0x1000       (dia chi cua x)
 *    pp  = 0x2000       (dia chi cua p)
 *
 *    *p  = 42           (gia tri tai dia chi p tro toi = x)
 *    *pp = 0x1000       (gia tri tai dia chi pp tro toi = p)
 *    **pp = 42          (gia tri tai dia chi ma *pp tro toi = x)
 *
 * =============================================================================
 */


void demo_double_pointer_basic() {
    printf("\n=== CON TRO TOI CON TRO - CO BAN ===\n");

    int x = 42;
    int *p = &x;
    int **pp = &p;

    printf("Gia tri:\n");
    printf("  x   = %d\n", x);
    printf("  *p  = %d\n", *p);
    printf("  **pp = %d\n", **pp);

    printf("\nDia chi:\n");
    printf("  &x  = %p (dia chi cua x)\n", (void*)&x);
    printf("  p   = %p (= &x)\n", (void*)p);
    printf("  &p  = %p (dia chi cua p)\n", (void*)&p);
    printf("  pp  = %p (= &p)\n", (void*)pp);
    printf("  *pp = %p (= p = &x)\n", (void*)*pp);

    printf("\nKiem tra:\n");
    printf("  pp == &p  ? %s\n", (pp == &p) ? "DUNG" : "SAI");
    printf("  *pp == p  ? %s\n", (*pp == p) ? "DUNG" : "SAI");
    printf("  **pp == x ? %s\n", (**pp == x) ? "DUNG" : "SAI");
}


/*
 * =============================================================================
 * PHAN 2: THAY DOI GIA TRI QUA DOUBLE POINTER
 * =============================================================================
 *
 * Thong qua double pointer, co the:
 * - Thay doi gia tri cua bien goc (**pp = ...)
 * - Thay doi dia chi ma con tro dang tro toi (*pp = ...)
 *
 * =============================================================================
 */


void demo_modify_through_double_pointer() {
    printf("\n=== THAY DOI GIA TRI QUA DOUBLE POINTER ===\n");

    int x = 10;
    int y = 20;
    int *p = &x;
    int **pp = &p;

    printf("Ban dau:\n");
    printf("  x = %d, y = %d\n", x, y);
    printf("  p tro toi x, *p = %d\n", *p);

    /* Thay doi gia tri cua x qua double pointer */
    **pp = 100;
    printf("\nSau **pp = 100:\n");
    printf("  x = %d (x da thay doi!)\n", x);

    /* Thay doi con tro p de tro toi y */
    *pp = &y;
    printf("\nSau *pp = &y:\n");
    printf("  p bay gio tro toi y\n");
    printf("  *p = %d\n", *p);
    printf("  **pp = %d\n", **pp);
}


/*
 * =============================================================================
 * PHAN 3: UNG DUNG 1 - THAY DOI CON TRO TRONG HAM
 * =============================================================================
 *
 * Van de: Muon mot ham thay doi gia tri cua CON TRO (khong phai gia tri no tro toi)
 *         => Phai truyen dia chi cua con tro (double pointer)
 *
 * Tuong tu:
 *   - Thay doi int trong ham    => truyen int*
 *   - Thay doi int* trong ham   => truyen int**
 *
 * =============================================================================
 */


/* SAI: Khong the thay doi con tro goc */
void allocate_wrong(int *p, int size) {
    p = (int*)malloc(size * sizeof(int));   /* Chi thay doi ban sao cua p */
    if (p) {
        for (int i = 0; i < size; i++) p[i] = i;
    }
    /* Khi ham ket thuc, p goc van la NULL */
}


/* DUNG: Dung double pointer de thay doi con tro goc */
void allocate_correct(int **pp, int size) {
    *pp = (int*)malloc(size * sizeof(int)); /* Thay doi con tro goc */
    if (*pp) {
        for (int i = 0; i < size; i++) {
            (*pp)[i] = i;
        }
    }
}


/* Ham giai phong va gan NULL */
void safe_free(int **pp) {
    if (*pp) {
        free(*pp);
        *pp = NULL;     /* Thay doi con tro goc thanh NULL */
    }
}


void demo_modify_pointer_in_function() {
    printf("\n=== THAY DOI CON TRO TRONG HAM ===\n");

    int *ptr1 = NULL;
    int *ptr2 = NULL;

    printf("1. Cach SAI: truyen int*\n");
    allocate_wrong(ptr1, 5);
    printf("   Sau allocate_wrong: ptr1 = %p (van la NULL!)\n", (void*)ptr1);

    printf("\n2. Cach DUNG: truyen int**\n");
    allocate_correct(&ptr2, 5);
    if (ptr2) {
        printf("   Sau allocate_correct: ptr2 = %p\n", (void*)ptr2);
        printf("   Gia tri: ");
        for (int i = 0; i < 5; i++) printf("%d ", ptr2[i]);
        printf("\n");

        safe_free(&ptr2);
        printf("   Sau safe_free: ptr2 = %p\n", (void*)ptr2);
    }
}


/*
 * =============================================================================
 * PHAN 4: UNG DUNG 2 - MANG CAC CHUOI (ARRAY OF STRINGS)
 * =============================================================================
 *
 * char *strings[] la mang cac con tro char
 * De truyen vao ham, dung char **strings
 *
 * =============================================================================
 */


void print_strings(char **strings, int count) {
    printf("Danh sach chuoi:\n");
    for (int i = 0; i < count; i++) {
        printf("  [%d]: %s\n", i, strings[i]);
    }
}


void sort_strings(char **strings, int count) {
    /* Sap xep theo thu tu alphabet (bubble sort) */
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(strings[j], strings[j+1]) > 0) {
                /* Hoan doi 2 con tro */
                char *temp = strings[j];
                strings[j] = strings[j+1];
                strings[j+1] = temp;
            }
        }
    }
}


void demo_array_of_strings() {
    printf("\n=== MANG CAC CHUOI (char **) ===\n");

    char *names[] = {"Charlie", "Alice", "Bob", "David"};
    int count = sizeof(names) / sizeof(names[0]);

    printf("Truoc khi sap xep:\n");
    print_strings(names, count);

    sort_strings(names, count);

    printf("\nSau khi sap xep:\n");
    print_strings(names, count);
}


/*
 * =============================================================================
 * PHAN 5: UNG DUNG 3 - MANG 2 CHIEU DONG
 * =============================================================================
 *
 * Tao mang 2 chieu voi kich thuoc xac dinh luc chay (runtime)
 *
 * =============================================================================
 */


/* Cap phat mang 2 chieu */
int** create_2d_array(int rows, int cols) {
    /* Cap phat mang cac con tro (moi dong) */
    int **arr = (int**)malloc(rows * sizeof(int*));
    if (!arr) return NULL;

    /* Cap phat tung dong */
    for (int i = 0; i < rows; i++) {
        arr[i] = (int*)malloc(cols * sizeof(int));
        if (!arr[i]) {
            /* Giai phong cac dong da cap phat neu that bai */
            for (int j = 0; j < i; j++) free(arr[j]);
            free(arr);
            return NULL;
        }
    }
    return arr;
}


/* Giai phong mang 2 chieu */
void free_2d_array(int **arr, int rows) {
    if (!arr) return;

    for (int i = 0; i < rows; i++) {
        free(arr[i]);
    }
    free(arr);
}


/* In mang 2 chieu */
void print_2d_array(int **arr, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%3d ", arr[i][j]);
        }
        printf("\n");
    }
}


void demo_dynamic_2d_array() {
    printf("\n=== MANG 2 CHIEU DONG ===\n");

    int rows = 3, cols = 4;

    int **matrix = create_2d_array(rows, cols);
    if (!matrix) {
        printf("Khong the cap phat bo nho!\n");
        return;
    }

    /* Khoi tao gia tri */
    int value = 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = value++;
        }
    }

    printf("Ma tran %dx%d:\n", rows, cols);
    print_2d_array(matrix, rows, cols);

    /* Giai phong */
    free_2d_array(matrix, rows);
    printf("\nDa giai phong bo nho.\n");
}


/*
 * =============================================================================
 * PHAN 6: UNG DUNG 4 - THAM SO MAIN (argc, argv)
 * =============================================================================
 *
 * int main(int argc, char **argv)
 * hoac
 * int main(int argc, char *argv[])
 *
 * argc: so luong tham so dong lenh
 * argv: mang cac chuoi tham so
 *
 * argv[0] = ten chuong trinh
 * argv[1] = tham so thu 1
 * argv[2] = tham so thu 2
 * ...
 *
 * =============================================================================
 */


void demo_command_line_args(int argc, char **argv) {
    printf("\n=== THAM SO DONG LENH (argc, argv) ===\n");

    printf("argc = %d (so luong tham so)\n", argc);
    printf("argv:\n");
    for (int i = 0; i < argc; i++) {
        printf("  argv[%d] = \"%s\"\n", i, argv[i]);
    }

    printf("\nCach truy cap khac:\n");
    char **p = argv;
    int count = 0;
    while (*p) {
        printf("  *p = \"%s\"\n", *p);
        p++;
        count++;
    }
}


/*
 * =============================================================================
 * PHAN 7: TRIPLE POINTER (int ***)
 * =============================================================================
 *
 * Hiem khi can dung, nhung khai niem tuong tu:
 * - int*** ppp tro toi int**
 * - ***ppp de lay gia tri int
 *
 * =============================================================================
 */


void demo_triple_pointer() {
    printf("\n=== TRIPLE POINTER (int ***) ===\n");

    int x = 42;
    int *p = &x;
    int **pp = &p;
    int ***ppp = &pp;

    printf("x    = %d\n", x);
    printf("*p   = %d\n", *p);
    printf("**pp = %d\n", **pp);
    printf("***ppp = %d\n", ***ppp);

    printf("\nTrong thuc te, hiem khi can dung triple pointer.\n");
    printf("Neu can, nen xem xet thiet ke lai cau truc du lieu.\n");
}


/*
 * =============================================================================
 * PHAN 8: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Viet ham swap 2 con tro
 *        void swap_pointers(int **pp1, int **pp2);
 *
 * Bai 2: Viet ham tao mang dong va tra ve qua tham so
 *        int create_array(int **arr, int size);
 *
 * Bai 3: Viet ham doc danh sach chuoi tu nguoi dung
 *        int read_strings(char ***strings, int *count);
 *
 * Bai 4: Viet ham nhan 2 ma tran dong
 *        int** multiply_matrices(int **a, int **b, int m, int n, int p);
 *
 * =============================================================================
 */


/* Bai tap mau: Swap 2 con tro */
void swap_pointers(int **pp1, int **pp2) {
    int *temp = *pp1;
    *pp1 = *pp2;
    *pp2 = temp;
}


void demo_exercises() {
    printf("\n=== BAI TAP MAU: SWAP 2 CON TRO ===\n");

    int a = 10, b = 20;
    int *p1 = &a;
    int *p2 = &b;

    printf("Truoc swap:\n");
    printf("  p1 tro toi %d, p2 tro toi %d\n", *p1, *p2);

    swap_pointers(&p1, &p2);

    printf("Sau swap:\n");
    printf("  p1 tro toi %d, p2 tro toi %d\n", *p1, *p2);
}


int main(int argc, char **argv) {
    printf("*************************************************************\n");
    printf("*          BAI 7: CON TRO TOI CON TRO (DOUBLE POINTER)      *\n");
    printf("*************************************************************\n");

    demo_double_pointer_basic();
    demo_modify_through_double_pointer();
    demo_modify_pointer_in_function();
    demo_array_of_strings();
    demo_dynamic_2d_array();
    demo_command_line_args(argc, argv);
    demo_triple_pointer();
    demo_exercises();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. int **pp la con tro tro toi con tro int*\n");
    printf("2. De thay doi con tro trong ham, truyen int**\n");
    printf("3. char **argv dung cho mang cac chuoi\n");
    printf("4. int** dung cho mang 2 chieu dong\n");
    printf("5. Hiem khi can triple pointer (int***)\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai07_Con_Tro_Toi_Con_Tro.c -o Bai07.exe
 *    Bai07.exe arg1 arg2 arg3
 *
 * Linux/Mac:
 *    gcc Bai07_Con_Tro_Toi_Con_Tro.c -o Bai07
 *    ./Bai07 arg1 arg2 arg3
 *
 * =============================================================================
 */
