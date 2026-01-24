/*
 * =============================================================================
 *                      BAI 9: CON TRO VA STRUCT
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu cach su dung con tro voi struct
 * - Biet toan tu -> (arrow operator)
 * - Hieu su khac biet giua truyen struct va truyen con tro struct
 * - Ung dung trong Embedded: cau truc du lieu sensor, giao tiep
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/*
 * =============================================================================
 * PHAN 1: KHAI BAO CON TRO TOI STRUCT
 * =============================================================================
 *
 * Cu phap:
 *    struct TenStruct *ptr;
 *    hoac:
 *    TenStruct *ptr;  (neu dung typedef)
 *
 * =============================================================================
 */


/* Dinh nghia struct */
typedef struct {
    int x;
    int y;
} Point;


typedef struct {
    char name[50];
    int age;
    float salary;
} Employee;


void demo_struct_pointer_basic() {
    printf("\n=== CON TRO TOI STRUCT - CO BAN ===\n");

    Point p1 = {10, 20};
    Point *ptr = &p1;       /* Con tro tro toi struct */

    printf("Truy cap thanh vien struct:\n");

    /* Cach 1: Dung (*ptr).member */
    printf("  (*ptr).x = %d\n", (*ptr).x);
    printf("  (*ptr).y = %d\n", (*ptr).y);

    /* Cach 2: Dung ptr->member (THUONG DUNG HON) */
    printf("  ptr->x = %d\n", ptr->x);
    printf("  ptr->y = %d\n", ptr->y);

    printf("\nToan tu -> la viet tat cua (*ptr).\n");
    printf("ptr->x tuong duong (*ptr).x\n");
}


/*
 * =============================================================================
 * PHAN 2: TOAN TU -> (ARROW OPERATOR)
 * =============================================================================
 *
 * ptr->member  tuong duong  (*ptr).member
 *
 * Toan tu -> de doc va viet hon khi lam viec voi con tro struct
 *
 * =============================================================================
 */


void demo_arrow_operator() {
    printf("\n=== TOAN TU -> (ARROW OPERATOR) ===\n");

    Employee emp = {"Nguyen Van A", 30, 1500.50};
    Employee *pEmp = &emp;

    printf("Thong tin nhan vien:\n");
    printf("  Ten:    %s\n", pEmp->name);
    printf("  Tuoi:   %d\n", pEmp->age);
    printf("  Luong:  %.2f\n", pEmp->salary);

    /* Thay doi gia tri qua con tro */
    pEmp->age = 31;
    pEmp->salary = 1700.00;

    printf("\nSau khi thay doi qua con tro:\n");
    printf("  Tuoi:   %d\n", pEmp->age);
    printf("  Luong:  %.2f\n", pEmp->salary);
}


/*
 * =============================================================================
 * PHAN 3: TRUYEN STRUCT VAO HAM
 * =============================================================================
 *
 * Co 2 cach truyen struct vao ham:
 *
 * 1. Truyen BANG GIA TRI (pass by value):
 *    - Ham nhan BAN SAO cua struct
 *    - Thay doi trong ham KHONG anh huong struct goc
 *    - TON BO NHO neu struct lon
 *
 * 2. Truyen BANG CON TRO (pass by reference):
 *    - Ham nhan DIA CHI cua struct
 *    - Thay doi trong ham SE anh huong struct goc
 *    - TIET KIEM BO NHO (chi truyen 4/8 bytes dia chi)
 *
 * =============================================================================
 */


/* Truyen bang gia tri - khong thay doi struct goc */
void modify_point_by_value(Point p) {
    p.x = 100;
    p.y = 200;
    printf("  Trong ham (by value): x = %d, y = %d\n", p.x, p.y);
}


/* Truyen bang con tro - thay doi struct goc */
void modify_point_by_pointer(Point *p) {
    p->x = 100;
    p->y = 200;
    printf("  Trong ham (by pointer): x = %d, y = %d\n", p->x, p->y);
}


/* Truyen bang const pointer - doc, khong sua duoc */
void print_point(const Point *p) {
    printf("Point: (%d, %d)\n", p->x, p->y);
    /* p->x = 0;  LOI! const khong cho sua */
}


void demo_struct_as_parameter() {
    printf("\n=== TRUYEN STRUCT VAO HAM ===\n");

    Point p1 = {10, 20};

    printf("1. Truyen bang GIA TRI:\n");
    printf("  Truoc: x = %d, y = %d\n", p1.x, p1.y);
    modify_point_by_value(p1);
    printf("  Sau:   x = %d, y = %d (KHONG DOI!)\n", p1.x, p1.y);

    printf("\n2. Truyen bang CON TRO:\n");
    Point p2 = {10, 20};
    printf("  Truoc: x = %d, y = %d\n", p2.x, p2.y);
    modify_point_by_pointer(&p2);
    printf("  Sau:   x = %d, y = %d (DA DOI!)\n", p2.x, p2.y);

    printf("\n3. Truyen bang CONST pointer (chi doc):\n");
    print_point(&p2);
}


/*
 * =============================================================================
 * PHAN 4: CAP PHAT DONG STRUCT
 * =============================================================================
 *
 * malloc(sizeof(TenStruct)) de cap phat struct tren heap
 * Phai free() khi khong dung nua
 *
 * =============================================================================
 */


/* Tao Employee moi tren heap */
Employee* create_employee(const char *name, int age, float salary) {
    Employee *emp = (Employee*)malloc(sizeof(Employee));
    if (emp) {
        strncpy(emp->name, name, sizeof(emp->name) - 1);
        emp->name[sizeof(emp->name) - 1] = '\0';
        emp->age = age;
        emp->salary = salary;
    }
    return emp;
}


/* Giai phong Employee */
void destroy_employee(Employee *emp) {
    free(emp);
}


/* In thong tin Employee */
void print_employee(const Employee *emp) {
    if (emp) {
        printf("  Ten: %s, Tuoi: %d, Luong: %.2f\n",
               emp->name, emp->age, emp->salary);
    }
}


void demo_dynamic_struct() {
    printf("\n=== CAP PHAT DONG STRUCT ===\n");

    Employee *emp1 = create_employee("Tran Van B", 25, 1200.00);
    Employee *emp2 = create_employee("Le Thi C", 28, 1400.00);

    if (emp1 && emp2) {
        printf("Danh sach nhan vien:\n");
        print_employee(emp1);
        print_employee(emp2);

        destroy_employee(emp1);
        destroy_employee(emp2);
        printf("\nDa giai phong bo nho.\n");
    }
}


/*
 * =============================================================================
 * PHAN 5: MANG CUA STRUCT VA CON TRO
 * =============================================================================
 */


void demo_array_of_structs() {
    printf("\n=== MANG STRUCT ===\n");

    Point points[] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}};
    int count = sizeof(points) / sizeof(points[0]);

    /* Duyet bang chi so */
    printf("Duyet bang chi so:\n");
    for (int i = 0; i < count; i++) {
        printf("  points[%d] = (%d, %d)\n", i, points[i].x, points[i].y);
    }

    /* Duyet bang con tro */
    printf("\nDuyet bang con tro:\n");
    Point *p = points;
    for (int i = 0; i < count; i++) {
        printf("  (p + %d) = (%d, %d)\n", i, (p + i)->x, (p + i)->y);
    }

    /* Cach khac: tang con tro */
    printf("\nDuyet bang tang con tro:\n");
    Point *end = points + count;
    for (Point *ptr = points; ptr < end; ptr++) {
        printf("  ptr->x = %d, ptr->y = %d\n", ptr->x, ptr->y);
    }
}


/*
 * =============================================================================
 * PHAN 6: STRUCT CHUA CON TRO (SELF-REFERENTIAL STRUCT)
 * =============================================================================
 *
 * Struct co the chua con tro tro toi chinh kieu cua no
 * => Dung de xay dung Linked List, Tree, Graph...
 *
 * =============================================================================
 */


/* Node cua Linked List */
typedef struct Node {
    int data;
    struct Node *next;      /* Con tro toi Node tiep theo */
} Node;


/* Tao node moi */
Node* create_node(int data) {
    Node *node = (Node*)malloc(sizeof(Node));
    if (node) {
        node->data = data;
        node->next = NULL;
    }
    return node;
}


/* Them node vao cuoi list */
void append_node(Node **head, int data) {
    Node *new_node = create_node(data);
    if (!new_node) return;

    if (*head == NULL) {
        *head = new_node;
        return;
    }

    Node *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}


/* In linked list */
void print_list(const Node *head) {
    printf("List: ");
    const Node *current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}


/* Giai phong linked list */
void free_list(Node *head) {
    Node *current = head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
}


void demo_linked_list() {
    printf("\n=== LINKED LIST (STRUCT CHUA CON TRO) ===\n");

    Node *list = NULL;

    append_node(&list, 10);
    append_node(&list, 20);
    append_node(&list, 30);
    append_node(&list, 40);

    print_list(list);

    free_list(list);
    printf("Da giai phong linked list.\n");
}


/*
 * =============================================================================
 * PHAN 7: UNG DUNG TRONG EMBEDDED
 * =============================================================================
 */


/* Cau truc packet UART */
typedef struct {
    uint8_t start_byte;
    uint8_t command;
    uint8_t length;
    uint8_t data[64];
    uint8_t checksum;
} UARTPacket;


/* Cau truc du lieu sensor */
typedef struct {
    uint32_t timestamp;
    int16_t temperature;    /* 0.01 do C */
    uint16_t humidity;      /* 0.01 % */
    uint16_t pressure;      /* 0.1 hPa */
} SensorReading;


/* Cau truc cau hinh GPIO */
typedef struct {
    volatile uint32_t *port_addr;   /* Dia chi thanh ghi port */
    uint8_t pin_number;
    uint8_t mode;                   /* 0: input, 1: output */
} GPIOConfig;


/* Parse packet UART */
int parse_uart_packet(const uint8_t *buffer, UARTPacket *packet) {
    if (buffer[0] != 0xAA) {
        return -1;  /* Sai start byte */
    }

    packet->start_byte = buffer[0];
    packet->command = buffer[1];
    packet->length = buffer[2];

    if (packet->length > 64) {
        return -2;  /* Du lieu qua dai */
    }

    for (int i = 0; i < packet->length; i++) {
        packet->data[i] = buffer[3 + i];
    }

    packet->checksum = buffer[3 + packet->length];
    return 0;
}


/* Doc du lieu sensor (mo phong) */
void read_sensor(SensorReading *reading) {
    reading->timestamp = 1234567890;
    reading->temperature = 2565;    /* 25.65 do C */
    reading->humidity = 6520;       /* 65.20 % */
    reading->pressure = 10132;      /* 1013.2 hPa */
}


void demo_embedded_structs() {
    printf("\n=== EMBEDDED: STRUCT TRONG GIAO TIEP ===\n");

    /* Parse UART packet */
    uint8_t rx_buffer[] = {0xAA, 0x01, 0x03, 0x10, 0x20, 0x30, 0x05};
    UARTPacket packet;

    if (parse_uart_packet(rx_buffer, &packet) == 0) {
        printf("UART Packet:\n");
        printf("  Command: 0x%02X\n", packet.command);
        printf("  Length:  %d\n", packet.length);
        printf("  Data:    ");
        for (int i = 0; i < packet.length; i++) {
            printf("0x%02X ", packet.data[i]);
        }
        printf("\n");
    }

    /* Doc sensor */
    SensorReading sensor;
    read_sensor(&sensor);

    printf("\nSensor Reading:\n");
    printf("  Timestamp:   %u\n", sensor.timestamp);
    printf("  Temperature: %.2f C\n", sensor.temperature / 100.0);
    printf("  Humidity:    %.2f %%\n", sensor.humidity / 100.0);
    printf("  Pressure:    %.1f hPa\n", sensor.pressure / 10.0);
}


/*
 * =============================================================================
 * PHAN 8: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Tao struct Rectangle voi width va height
 *        Viet ham tinh dien tich, chu vi su dung con tro
 *
 * Bai 2: Tao mang struct Student (name, score)
 *        Viet ham tim sinh vien co diem cao nhat
 *
 * Bai 3: Implement doubly linked list (co con tro prev va next)
 *
 * Bai 4: Tao struct cau hinh LED (port, pin, state)
 *        Viet ham toggle_led su dung con tro
 *
 * =============================================================================
 */


int main() {
    printf("*************************************************************\n");
    printf("*               BAI 9: CON TRO VA STRUCT                    *\n");
    printf("*************************************************************\n");

    demo_struct_pointer_basic();
    demo_arrow_operator();
    demo_struct_as_parameter();
    demo_dynamic_struct();
    demo_array_of_structs();
    demo_linked_list();
    demo_embedded_structs();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. ptr->member tuong duong (*ptr).member\n");
    printf("2. Nen truyen struct bang con tro de tiet kiem bo nho\n");
    printf("3. Dung const khi chi doc, khong thay doi struct\n");
    printf("4. malloc(sizeof(Struct)) de cap phat dong\n");
    printf("5. Struct co the chua con tro toi chinh no (linked list)\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai09_Con_Tro_Va_Struct.c -o Bai09.exe
 *    Bai09.exe
 *
 * Linux/Mac:
 *    gcc Bai09_Con_Tro_Va_Struct.c -o Bai09
 *    ./Bai09
 *
 * =============================================================================
 */
