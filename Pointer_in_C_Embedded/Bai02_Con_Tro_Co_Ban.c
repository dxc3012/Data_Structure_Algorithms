/*
 * =============================================================================
 *              BAI 2: CON TRO CO BAN - KHAI BAO, TOAN TU & VA *
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu con tro la gi
 * - Biet cach khai bao con tro
 * - Thanh thao toan tu & (address-of) va * (dereference)
 * - Hieu moi quan he giua con tro va bien
 *
 * =============================================================================
 */

#include <stdio.h>

/*
 * =============================================================================
 * PHAN 1: CON TRO LA GI?
 * =============================================================================
 *
 * Con tro (Pointer) la mot BIEN dac biet:
 * - Thay vi luu GIA TRI truc tiep, no luu DIA CHI cua mot bien khac
 * - Thong qua con tro, ta co the TRUY CAP va THAY DOI bien goc
 *
 * Hinh dung:
 *
 *    Bien thuong:                  Con tro:
 *    +---------+                   +---------+
 *    |   42    |  <- gia tri       | 0x1000  |  <- dia chi cua bien khac
 *    +---------+                   +---------+
 *    | 0x1000  |  <- dia chi       | 0x2000  |  <- dia chi cua con tro
 *    +---------+                   +---------+
 *
 *
 * Vi du cu the:
 *
 *    int x = 42;      // Bien x chua gia tri 42, dia chi la 0x1000
 *    int *p = &x;     // Con tro p chua dia chi 0x1000 (tro toi x)
 *
 *    Bo nho:
 *    +------------+------------+
 *    | Dia chi    | Gia tri    |
 *    +------------+------------+
 *    | 0x1000     |     42     |  <- bien x
 *    | 0x2000     |   0x1000   |  <- con tro p (chua dia chi cua x)
 *    +------------+------------+
 *
 * =============================================================================
 */


/*
 * =============================================================================
 * PHAN 2: KHAI BAO CON TRO
 * =============================================================================
 *
 * Cu phap:   kieu_du_lieu *ten_con_tro;
 *
 * Vi du:
 *    int *p;        // Con tro tro toi kieu int
 *    char *c;       // Con tro tro toi kieu char
 *    float *f;      // Con tro tro toi kieu float
 *    double *d;     // Con tro tro toi kieu double
 *
 * Luu y:
 * - Dau * co the dat sat kieu hoac sat ten:
 *      int* p;   // Cung dung
 *      int *p;   // Cung dung
 *      int * p;  // Cung dung
 *
 * - Nhung khi khai bao nhieu con tro tren 1 dong:
 *      int *p, *q;    // Ca p va q deu la con tro
 *      int* p, q;     // CHI CO p la con tro, q la int thuong!
 *
 *   => Nen khai bao moi con tro tren mot dong rieng biet
 *
 * =============================================================================
 */


/*
 * =============================================================================
 * PHAN 3: TOAN TU & (ADDRESS-OF)
 * =============================================================================
 *
 * Toan tu & dat truoc mot bien de LAY DIA CHI cua bien do
 *
 * Cu phap:   &ten_bien
 *
 * Vi du:
 *    int x = 10;
 *    printf("%p", &x);   // In ra dia chi cua x
 *
 * Ung dung:
 * - Gan dia chi cho con tro:  int *p = &x;
 * - Truyen dia chi vao ham:   scanf("%d", &x);
 *
 * =============================================================================
 */


/*
 * =============================================================================
 * PHAN 4: TOAN TU * (DEREFERENCE / INDIRECTION)
 * =============================================================================
 *
 * Toan tu * dat truoc con tro de TRUY CAP GIA TRI tai dia chi ma no tro toi
 *
 * Cu phap:   *ten_con_tro
 *
 * Vi du:
 *    int x = 10;
 *    int *p = &x;
 *
 *    printf("%d", *p);   // In ra 10 (gia tri tai dia chi p tro toi)
 *    *p = 20;            // Thay doi gia tri cua x thanh 20
 *
 * Luu y:
 * - * trong khai bao: chi dinh day la con tro
 * - * trong bieu thuc: truy cap gia tri (dereference)
 *
 *    int *p = &x;    // * o day la KHAI BAO con tro
 *    *p = 20;        // * o day la DEREFERENCE (truy cap gia tri)
 *
 * =============================================================================
 */


void demo_basic_pointer() {
    printf("\n=== DEMO CON TRO CO BAN ===\n");

    int x = 42;         /* Bien thuong */
    int *p = &x;        /* Con tro tro toi x */

    printf("Bien x:\n");
    printf("  Gia tri : %d\n", x);
    printf("  Dia chi : %p\n", (void*)&x);

    printf("\nCon tro p:\n");
    printf("  Gia tri cua p (dia chi ma p luu): %p\n", (void*)p);
    printf("  Dia chi cua p (dia chi cua chinh p): %p\n", (void*)&p);
    printf("  *p (gia tri tai dia chi p tro toi): %d\n", *p);

    printf("\nKiem tra: &x == p ? %s\n", (&x == p) ? "DUNG" : "SAI");
    printf("Kiem tra: x == *p ? %s\n", (x == *p) ? "DUNG" : "SAI");
}


void demo_modify_through_pointer() {
    printf("\n=== THAY DOI GIA TRI QUA CON TRO ===\n");

    int x = 100;
    int *p = &x;

    printf("Ban dau:\n");
    printf("  x = %d\n", x);
    printf("  *p = %d\n", *p);

    /* Thay doi gia tri cua x THONG QUA con tro p */
    *p = 200;

    printf("\nSau khi *p = 200:\n");
    printf("  x = %d  (x cung thay doi!)\n", x);
    printf("  *p = %d\n", *p);

    /* Thay doi truc tiep x */
    x = 300;

    printf("\nSau khi x = 300:\n");
    printf("  x = %d\n", x);
    printf("  *p = %d  (*p cung thay doi!)\n", *p);
}


void demo_pointer_types() {
    printf("\n=== CON TRO VOI CAC KIEU DU LIEU KHAC NHAU ===\n");

    char c = 'A';
    int i = 100;
    float f = 3.14f;
    double d = 2.71828;

    char *pc = &c;
    int *pi = &i;
    float *pf = &f;
    double *pd = &d;

    printf("char    c = '%c', *pc = '%c'\n", c, *pc);
    printf("int     i = %d, *pi = %d\n", i, *pi);
    printf("float   f = %.2f, *pf = %.2f\n", f, *pf);
    printf("double  d = %.5f, *pd = %.5f\n", d, *pd);

    printf("\nKich thuoc cac con tro (deu bang nhau):\n");
    printf("  sizeof(pc) = %zu bytes\n", sizeof(pc));
    printf("  sizeof(pi) = %zu bytes\n", sizeof(pi));
    printf("  sizeof(pf) = %zu bytes\n", sizeof(pf));
    printf("  sizeof(pd) = %zu bytes\n", sizeof(pd));

    /*
     * Ghi chu: TAT CA con tro deu co kich thuoc NHAT NHAU
     * (4 bytes tren he thong 32-bit, 8 bytes tren he thong 64-bit)
     * Vi con tro chi luu DIA CHI, khong luu gia tri thuc te
     *
     * Nhung kieu cua con tro van QUAN TRONG vi:
     * - No quyet dinh bao nhieu bytes duoc doc/ghi khi dereference
     * - No quyet dinh buoc nhay khi tang/giam con tro
     */
}


void demo_pointer_null() {
    printf("\n=== CON TRO NULL ===\n");

    /*
     * Con tro NULL la con tro khong tro toi bat ky vung nho nao
     * Gia tri cua NULL thuong la 0
     *
     * Luon khoi tao con tro bang NULL neu chua gan gia tri
     * De tranh "Wild Pointer" (con tro hoang)
     */

    int *p = NULL;      /* Cach 1: Dung NULL */
    int *q = 0;         /* Cach 2: Dung 0 */
    // int *r;          /* SAI: Wild pointer, gia tri khong xac dinh! */

    printf("p = %p (NULL)\n", (void*)p);
    printf("q = %p (NULL)\n", (void*)q);

    /* Kiem tra truoc khi su dung con tro */
    if (p != NULL) {
        printf("*p = %d\n", *p);
    } else {
        printf("p la NULL, khong the dereference!\n");
    }

    /* Hoac viet ngan gon */
    if (p) {
        /* p != NULL */
        printf("p dang tro toi mot dia chi hop le\n");
    } else {
        /* p == NULL */
        printf("p la NULL\n");
    }
}


void demo_pointer_reassignment() {
    printf("\n=== THAY DOI CON TRO TRO TOI BIEN KHAC ===\n");

    int a = 10;
    int b = 20;
    int *p = &a;    /* p tro toi a */

    printf("Ban dau: p tro toi a\n");
    printf("  a = %d, b = %d, *p = %d\n", a, b, *p);

    p = &b;         /* Thay doi: p bay gio tro toi b */

    printf("\nSau khi p = &b: p tro toi b\n");
    printf("  a = %d, b = %d, *p = %d\n", a, b, *p);

    *p = 30;        /* Thay doi b thong qua p */

    printf("\nSau khi *p = 30:\n");
    printf("  a = %d, b = %d (b bi thay doi), *p = %d\n", a, b, *p);
}


void demo_multiple_pointers() {
    printf("\n=== NHIEU CON TRO TRO TOI CUNG MOT BIEN ===\n");

    int x = 100;
    int *p1 = &x;
    int *p2 = &x;
    int *p3 = p1;   /* p3 cung tro toi x (copy gia tri tu p1) */

    printf("x = %d\n", x);
    printf("*p1 = %d, *p2 = %d, *p3 = %d\n", *p1, *p2, *p3);

    /* Thay doi qua p1 -> anh huong toi tat ca */
    *p1 = 200;

    printf("\nSau khi *p1 = 200:\n");
    printf("x = %d\n", x);
    printf("*p1 = %d, *p2 = %d, *p3 = %d\n", *p1, *p2, *p3);
}


/*
 * =============================================================================
 * PHAN 5: TOM TAT CU PHAP
 * =============================================================================
 *
 *    int x = 10;      // Khai bao bien thuong
 *    int *p;          // Khai bao con tro (chua khoi tao)
 *    int *p = NULL;   // Khai bao con tro, khoi tao NULL (nen lam)
 *    int *p = &x;     // Khai bao con tro, khoi tao tro toi x
 *
 *    &x               // Lay dia chi cua x
 *    *p               // Lay gia tri tai dia chi p tro toi
 *
 *    p = &x;          // Gan con tro tro toi x
 *    *p = 20;         // Thay doi gia tri tai dia chi p tro toi
 *
 * =============================================================================
 */


/*
 * =============================================================================
 * PHAN 6: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Khai bao 2 bien int a = 5, b = 10
 *        Khai bao con tro tro toi a
 *        Doi gia tri cua a thanh 15 THONG QUA con tro
 *        In ket qua de kiem tra
 *
 * Bai 2: Khai bao con tro tro toi a
 *        Sau do thay doi de no tro toi b
 *        In ra gia tri *p truoc va sau khi thay doi
 *
 * Bai 3: Viet chuong trinh hoan doi (swap) gia tri 2 bien
 *        Su dung con tro (chua can dung ham)
 *
 * Bai 4: Khai bao 3 con tro cung tro toi 1 bien
 *        Thay doi gia tri thong qua con tro thu 2
 *        In ra gia tri cua ca 3 con tro de kiem tra
 *
 * =============================================================================
 */


/* Bai tap 3 mau: Swap khong dung ham */
void demo_swap_exercise() {
    printf("\n=== BAI TAP: SWAP 2 BIEN ===\n");

    int a = 5;
    int b = 10;
    int *pa = &a;
    int *pb = &b;
    int temp;

    printf("Truoc khi swap: a = %d, b = %d\n", a, b);

    /* Swap thong qua con tro */
    temp = *pa;
    *pa = *pb;
    *pb = temp;

    printf("Sau khi swap:   a = %d, b = %d\n", a, b);
}


int main() {
    printf("*************************************************************\n");
    printf("*       BAI 2: CON TRO CO BAN - KHAI BAO, & VA *            *\n");
    printf("*************************************************************\n");

    demo_basic_pointer();
    demo_modify_through_pointer();
    demo_pointer_types();
    demo_pointer_null();
    demo_pointer_reassignment();
    demo_multiple_pointers();
    demo_swap_exercise();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. Con tro la bien luu DIA CHI cua bien khac\n");
    printf("2. Toan tu & : lay dia chi\n");
    printf("3. Toan tu * : truy cap gia tri (dereference)\n");
    printf("4. Luon khoi tao con tro = NULL neu chua gan gia tri\n");
    printf("5. Kiem tra NULL truoc khi dereference\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai02_Con_Tro_Co_Ban.c -o Bai02.exe
 *    Bai02.exe
 *
 * Linux/Mac:
 *    gcc Bai02_Con_Tro_Co_Ban.c -o Bai02
 *    ./Bai02
 *
 * =============================================================================
 */
