/*
 * =============================================================================
 *                  BAI 10: SHALLOW COPY VS DEEP COPY
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu su khac biet giua Shallow Copy va Deep Copy
 * - Biet khi nao can Deep Copy
 * - Implement Deep Copy cho struct chua con tro
 * - Tranh loi khi copy struct
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * =============================================================================
 * PHAN 1: SHALLOW COPY LA GI?
 * =============================================================================
 *
 * Shallow Copy (Copy nong):
 * - Chi copy GIA TRI cua cac thanh vien struct
 * - Neu struct chua CON TRO, chi copy DIA CHI (khong copy du lieu)
 * - 2 struct se cung tro toi CUNG MOT VUNG NHO
 *
 * Van de:
 * - Thay doi qua struct nay se anh huong struct kia
 * - free() mot struct co the lam hong struct kia
 * - Double free error
 *
 * =============================================================================
 */


/* Struct KHONG chua con tro - Shallow Copy an toan */
typedef struct {
    int x;
    int y;
} Point;


/* Struct CHUA con tro - Shallow Copy NGUY HIEM */
typedef struct {
    char *name;     /* Con tro! */
    int age;
} PersonPtr;


void demo_shallow_copy_safe() {
    printf("\n=== SHALLOW COPY - TRUONG HOP AN TOAN ===\n");
    printf("(Struct KHONG chua con tro)\n\n");

    Point p1 = {10, 20};
    Point p2 = p1;          /* Shallow copy - AN TOAN */

    printf("Truoc khi thay doi:\n");
    printf("  p1 = (%d, %d)\n", p1.x, p1.y);
    printf("  p2 = (%d, %d)\n", p2.x, p2.y);

    p2.x = 100;
    p2.y = 200;

    printf("\nSau khi thay doi p2:\n");
    printf("  p1 = (%d, %d) (KHONG bi anh huong)\n", p1.x, p1.y);
    printf("  p2 = (%d, %d)\n", p2.x, p2.y);

    printf("\n=> Shallow copy AN TOAN khi struct khong chua con tro.\n");
}


void demo_shallow_copy_dangerous() {
    printf("\n=== SHALLOW COPY - TRUONG HOP NGUY HIEM ===\n");
    printf("(Struct CHUA con tro)\n\n");

    /* Tao person1 voi malloc */
    PersonPtr person1;
    person1.name = (char*)malloc(50);
    strcpy(person1.name, "Nguyen Van A");
    person1.age = 25;

    /* Shallow copy - CHI COPY DIA CHI! */
    PersonPtr person2 = person1;

    printf("Sau shallow copy:\n");
    printf("  person1.name = \"%s\", dia chi = %p\n", person1.name, (void*)person1.name);
    printf("  person2.name = \"%s\", dia chi = %p\n", person2.name, (void*)person2.name);
    printf("  => CUNG DIA CHI! Ca 2 tro toi cung vung nho.\n");

    /* Thay doi qua person2 */
    strcpy(person2.name, "Tran Van B");
    person2.age = 30;

    printf("\nSau khi thay doi person2.name:\n");
    printf("  person1.name = \"%s\" (BI ANH HUONG!)\n", person1.name);
    printf("  person2.name = \"%s\"\n", person2.name);

    /*
     * VAN DE LON: Neu free(person1.name), thi person2.name tro toi vung nho
     * da bi giai phong => Dangling Pointer!
     *
     * Neu free() ca 2 => Double Free Error!
     */

    printf("\n=> NGUY HIEM! Ca 2 struct cung tro toi 1 vung nho.\n");
    printf("   free() mot cai se lam hong cai kia.\n");

    /* Chi free 1 lan */
    free(person1.name);
    /* person2.name bay gio la dangling pointer! */
}


/*
 * =============================================================================
 * PHAN 2: DEEP COPY LA GI?
 * =============================================================================
 *
 * Deep Copy (Copy sau):
 * - Copy GIA TRI cua cac thanh vien struct
 * - Neu struct chua CON TRO, cap phat VUNG NHO MOI va copy DU LIEU
 * - 2 struct hoan toan DOC LAP
 *
 * Uu diem:
 * - An toan, khong anh huong lan nhau
 * - Co the free() doc lap
 *
 * Nhuoc diem:
 * - Ton them bo nho
 * - Phai viet code copy thu cong
 *
 * =============================================================================
 */


/* Ham deep copy cho PersonPtr */
int deep_copy_person(PersonPtr *dest, const PersonPtr *src) {
    /* Copy age (gia tri thuong) */
    dest->age = src->age;

    /* Deep copy name (cap phat moi va copy du lieu) */
    if (src->name) {
        dest->name = (char*)malloc(strlen(src->name) + 1);
        if (dest->name == NULL) {
            return -1;  /* Loi cap phat */
        }
        strcpy(dest->name, src->name);
    } else {
        dest->name = NULL;
    }

    return 0;   /* Thanh cong */
}


/* Ham giai phong PersonPtr */
void free_person(PersonPtr *person) {
    if (person->name) {
        free(person->name);
        person->name = NULL;
    }
}


void demo_deep_copy() {
    printf("\n=== DEEP COPY ===\n\n");

    /* Tao person1 */
    PersonPtr person1;
    person1.name = (char*)malloc(50);
    strcpy(person1.name, "Nguyen Van A");
    person1.age = 25;

    /* Deep copy */
    PersonPtr person2;
    if (deep_copy_person(&person2, &person1) != 0) {
        printf("Loi cap phat bo nho!\n");
        free_person(&person1);
        return;
    }

    printf("Sau deep copy:\n");
    printf("  person1.name = \"%s\", dia chi = %p\n", person1.name, (void*)person1.name);
    printf("  person2.name = \"%s\", dia chi = %p\n", person2.name, (void*)person2.name);
    printf("  => KHAC DIA CHI! Moi struct co vung nho rieng.\n");

    /* Thay doi person2 */
    strcpy(person2.name, "Tran Van B");
    person2.age = 30;

    printf("\nSau khi thay doi person2.name:\n");
    printf("  person1.name = \"%s\" (KHONG bi anh huong)\n", person1.name);
    printf("  person2.name = \"%s\"\n", person2.name);

    /* Co the free doc lap */
    free_person(&person1);
    free_person(&person2);

    printf("\n=> AN TOAN! 2 struct hoan toan doc lap.\n");
}


/*
 * =============================================================================
 * PHAN 3: VI DU PHUC TAP HON - STRUCT LONG NHAU
 * =============================================================================
 */


/* Struct voi nhieu con tro */
typedef struct {
    char *first_name;
    char *last_name;
    int *scores;        /* Mang diem dong */
    int score_count;
} Student;


/* Tao Student moi */
Student* create_student(const char *first, const char *last,
                        const int *scores, int count) {
    Student *s = (Student*)malloc(sizeof(Student));
    if (!s) return NULL;

    /* Deep copy first_name */
    s->first_name = (char*)malloc(strlen(first) + 1);
    if (!s->first_name) {
        free(s);
        return NULL;
    }
    strcpy(s->first_name, first);

    /* Deep copy last_name */
    s->last_name = (char*)malloc(strlen(last) + 1);
    if (!s->last_name) {
        free(s->first_name);
        free(s);
        return NULL;
    }
    strcpy(s->last_name, last);

    /* Deep copy scores */
    s->score_count = count;
    if (count > 0 && scores) {
        s->scores = (int*)malloc(count * sizeof(int));
        if (!s->scores) {
            free(s->last_name);
            free(s->first_name);
            free(s);
            return NULL;
        }
        memcpy(s->scores, scores, count * sizeof(int));
    } else {
        s->scores = NULL;
    }

    return s;
}


/* Deep copy Student */
Student* clone_student(const Student *src) {
    if (!src) return NULL;
    return create_student(src->first_name, src->last_name,
                          src->scores, src->score_count);
}


/* Giai phong Student */
void free_student(Student *s) {
    if (s) {
        free(s->first_name);
        free(s->last_name);
        free(s->scores);
        free(s);
    }
}


/* In thong tin Student */
void print_student(const Student *s) {
    if (!s) return;
    printf("  Ho ten: %s %s\n", s->first_name, s->last_name);
    printf("  Diem: ");
    for (int i = 0; i < s->score_count; i++) {
        printf("%d ", s->scores[i]);
    }
    printf("\n");
}


void demo_complex_deep_copy() {
    printf("\n=== DEEP COPY STRUCT PHUC TAP ===\n\n");

    int scores[] = {85, 90, 78, 92, 88};
    Student *s1 = create_student("Nguyen", "An", scores, 5);

    printf("Student 1 (ban goc):\n");
    print_student(s1);

    /* Deep copy */
    Student *s2 = clone_student(s1);

    printf("\nStudent 2 (deep copy):\n");
    print_student(s2);

    /* Kiem tra dia chi */
    printf("\nKiem tra dia chi:\n");
    printf("  s1->first_name = %p\n", (void*)s1->first_name);
    printf("  s2->first_name = %p (KHAC!)\n", (void*)s2->first_name);
    printf("  s1->scores = %p\n", (void*)s1->scores);
    printf("  s2->scores = %p (KHAC!)\n", (void*)s2->scores);

    /* Thay doi s2 */
    strcpy(s2->first_name, "Tran");
    s2->scores[0] = 100;

    printf("\nSau khi thay doi s2:\n");
    printf("Student 1:\n");
    print_student(s1);
    printf("Student 2:\n");
    print_student(s2);

    printf("=> s1 KHONG bi anh huong!\n");

    free_student(s1);
    free_student(s2);
}


/*
 * =============================================================================
 * PHAN 4: MEMCPY - SHALLOW HAY DEEP?
 * =============================================================================
 *
 * memcpy() chi copy byte-by-byte
 * => Day la SHALLOW COPY!
 *
 * memcpy khong biet cau truc du lieu, chi copy gia tri cac bytes
 * Neu struct chua con tro, memcpy chi copy dia chi, khong copy du lieu
 *
 * =============================================================================
 */


void demo_memcpy_shallow() {
    printf("\n=== MEMCPY LA SHALLOW COPY ===\n\n");

    PersonPtr p1;
    p1.name = (char*)malloc(50);
    strcpy(p1.name, "Original");
    p1.age = 25;

    PersonPtr p2;
    memcpy(&p2, &p1, sizeof(PersonPtr));    /* Shallow copy! */

    printf("Sau memcpy:\n");
    printf("  p1.name = %p\n", (void*)p1.name);
    printf("  p2.name = %p (GIONG NHAU!)\n", (void*)p2.name);

    printf("\n=> memcpy chi copy bytes, khong phai deep copy.\n");
    printf("   Voi struct chua con tro, phai tu viet ham deep copy.\n");

    /* Chi free 1 lan */
    free(p1.name);
}


/*
 * =============================================================================
 * PHAN 5: BANG SO SANH
 * =============================================================================
 *
 * | Dac diem          | Shallow Copy          | Deep Copy              |
 * |-------------------|-----------------------|------------------------|
 * | Copy con tro      | Chi copy dia chi      | Cap phat moi, copy data|
 * | Vung nho          | Chia se               | Doc lap                |
 * | Thay doi          | Anh huong lan nhau    | Khong anh huong        |
 * | free()            | Chi free 1 lan        | Free doc lap           |
 * | Toc do            | Nhanh                 | Cham hon               |
 * | Bo nho            | It hon                | Nhieu hon              |
 * | Code              | Tu dong (=, memcpy)   | Viet thu cong          |
 *
 * =============================================================================
 */


/*
 * =============================================================================
 * PHAN 6: UNG DUNG TRONG EMBEDDED
 * =============================================================================
 *
 * Trong Embedded:
 * - Thuong tranh malloc/free (dung static allocation)
 * - Deep copy van can thiet khi lam viec voi buffer
 * - Can than khi copy struct chua con tro toi buffer
 *
 * =============================================================================
 */


/* Struct message voi buffer */
typedef struct {
    uint8_t id;
    uint8_t *data;      /* Con tro toi buffer */
    uint8_t length;
} Message;


/* Deep copy message (dung buffer cho truoc) */
void copy_message(Message *dest, const Message *src, uint8_t *dest_buffer) {
    dest->id = src->id;
    dest->length = src->length;
    dest->data = dest_buffer;   /* Dung buffer moi */

    /* Copy du lieu */
    for (int i = 0; i < src->length; i++) {
        dest->data[i] = src->data[i];
    }
}


void demo_embedded_copy() {
    printf("\n=== EMBEDDED: COPY MESSAGE ===\n\n");

    /* Buffer co dinh (khong dung malloc) */
    uint8_t buffer1[32] = {0xAA, 0x55, 0x01, 0x02, 0x03};
    uint8_t buffer2[32];

    Message msg1 = {1, buffer1, 5};

    /* Deep copy voi buffer cho truoc */
    Message msg2;
    copy_message(&msg2, &msg1, buffer2);

    printf("msg1: id=%d, data=%p, values=", msg1.id, (void*)msg1.data);
    for (int i = 0; i < msg1.length; i++) printf("0x%02X ", msg1.data[i]);
    printf("\n");

    printf("msg2: id=%d, data=%p, values=", msg2.id, (void*)msg2.data);
    for (int i = 0; i < msg2.length; i++) printf("0x%02X ", msg2.data[i]);
    printf("\n");

    /* Thay doi msg2 */
    msg2.data[0] = 0xFF;

    printf("\nSau khi thay doi msg2.data[0]:\n");
    printf("  msg1.data[0] = 0x%02X (KHONG bi anh huong)\n", msg1.data[0]);
    printf("  msg2.data[0] = 0x%02X\n", msg2.data[0]);
}


/*
 * =============================================================================
 * PHAN 7: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Tao struct Book voi title (char*), author (char*), year (int)
 *        Viet ham deep_copy_book va free_book
 *
 * Bai 2: Tao struct Array voi data (int*) va size
 *        Viet ham clone_array va concat_arrays
 *
 * Bai 3: Tao struct LinkedList
 *        Viet ham deep copy toan bo linked list
 *
 * =============================================================================
 */


int main() {
    printf("*************************************************************\n");
    printf("*           BAI 10: SHALLOW COPY VS DEEP COPY               *\n");
    printf("*************************************************************\n");

    demo_shallow_copy_safe();
    demo_shallow_copy_dangerous();
    demo_deep_copy();
    demo_complex_deep_copy();
    demo_memcpy_shallow();
    demo_embedded_copy();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. Shallow Copy: chi copy gia tri, con tro chia se vung nho\n");
    printf("2. Deep Copy: cap phat moi va copy du lieu, doc lap hoan toan\n");
    printf("3. Struct KHONG chua con tro: Shallow Copy an toan\n");
    printf("4. Struct CHUA con tro: Can Deep Copy\n");
    printf("5. memcpy la Shallow Copy, khong phai Deep Copy\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai10_Shallow_Copy_vs_Deep_Copy.c -o Bai10.exe
 *    Bai10.exe
 *
 * Linux/Mac:
 *    gcc Bai10_Shallow_Copy_vs_Deep_Copy.c -o Bai10
 *    ./Bai10
 *
 * =============================================================================
 */
