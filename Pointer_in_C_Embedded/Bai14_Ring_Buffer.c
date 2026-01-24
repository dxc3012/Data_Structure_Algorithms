/*
 * =============================================================================
 *                    BAI 14: RING BUFFER (CIRCULAR BUFFER)
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu Ring Buffer la gi va tai sao can dung
 * - Implement Ring Buffer bang con tro
 * - Ung dung trong Embedded: UART RX/TX buffer, sensor data
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/*
 * =============================================================================
 * PHAN 1: RING BUFFER LA GI?
 * =============================================================================
 *
 * Ring Buffer (hay Circular Buffer) la cau truc du lieu:
 * - Dung mang co dinh lam buffer
 * - Khi den cuoi mang, quay lai dau (vong tron)
 * - FIFO: First In First Out
 *
 * Tai sao can Ring Buffer trong Embedded?
 * - UART nhan du lieu lien tuc, can buffer de xu ly sau
 * - Khong dung malloc/free (an toan, khong fragmentation)
 * - Hieu suat cao, O(1) cho push/pop
 *
 * Cau truc:
 *
 *    +---+---+---+---+---+---+---+---+
 *    | D | E |   |   |   | A | B | C |
 *    +---+---+---+---+---+---+---+---+
 *          ^               ^
 *          |               |
 *        head            tail
 *        (ghi)           (doc)
 *
 * =============================================================================
 */


/*
 * =============================================================================
 * PHAN 2: IMPLEMENT RING BUFFER DON GIAN
 * =============================================================================
 */


#define RING_BUFFER_SIZE    16


typedef struct {
    uint8_t buffer[RING_BUFFER_SIZE];
    volatile uint8_t head;      /* Vi tri ghi tiep theo */
    volatile uint8_t tail;      /* Vi tri doc tiep theo */
} RingBuffer;


/* Khoi tao ring buffer */
void rb_init(RingBuffer *rb) {
    rb->head = 0;
    rb->tail = 0;
    memset(rb->buffer, 0, RING_BUFFER_SIZE);
}


/* Kiem tra buffer rong */
bool rb_is_empty(RingBuffer *rb) {
    return (rb->head == rb->tail);
}


/* Kiem tra buffer day */
bool rb_is_full(RingBuffer *rb) {
    return (((rb->head + 1) % RING_BUFFER_SIZE) == rb->tail);
}


/* So phan tu trong buffer */
uint8_t rb_count(RingBuffer *rb) {
    return (rb->head - rb->tail + RING_BUFFER_SIZE) % RING_BUFFER_SIZE;
}


/* Them du lieu vao buffer */
bool rb_push(RingBuffer *rb, uint8_t data) {
    if (rb_is_full(rb)) {
        return false;   /* Buffer day */
    }

    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1) % RING_BUFFER_SIZE;
    return true;
}


/* Lay du lieu tu buffer */
bool rb_pop(RingBuffer *rb, uint8_t *data) {
    if (rb_is_empty(rb)) {
        return false;   /* Buffer rong */
    }

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % RING_BUFFER_SIZE;
    return true;
}


/* Xem du lieu (khong xoa) */
bool rb_peek(RingBuffer *rb, uint8_t *data) {
    if (rb_is_empty(rb)) {
        return false;
    }

    *data = rb->buffer[rb->tail];
    return true;
}


/* In trang thai buffer (debug) */
void rb_print(RingBuffer *rb) {
    printf("Buffer [head=%d, tail=%d, count=%d]: ",
           rb->head, rb->tail, rb_count(rb));

    if (rb_is_empty(rb)) {
        printf("(empty)");
    } else {
        uint8_t idx = rb->tail;
        while (idx != rb->head) {
            printf("%02X ", rb->buffer[idx]);
            idx = (idx + 1) % RING_BUFFER_SIZE;
        }
    }
    printf("\n");
}


void demo_basic_ring_buffer() {
    printf("\n=== RING BUFFER CO BAN ===\n");

    RingBuffer rb;
    rb_init(&rb);

    printf("Khoi tao:\n  ");
    rb_print(&rb);

    /* Push du lieu */
    printf("\nPush 5 phan tu:\n");
    for (int i = 0; i < 5; i++) {
        rb_push(&rb, 0x10 + i);
    }
    printf("  ");
    rb_print(&rb);

    /* Pop du lieu */
    printf("\nPop 3 phan tu:\n");
    uint8_t data;
    for (int i = 0; i < 3; i++) {
        if (rb_pop(&rb, &data)) {
            printf("  Pop: 0x%02X\n", data);
        }
    }
    printf("  ");
    rb_print(&rb);

    /* Push them */
    printf("\nPush them 4 phan tu:\n");
    for (int i = 0; i < 4; i++) {
        rb_push(&rb, 0x20 + i);
    }
    printf("  ");
    rb_print(&rb);

    /* Peek */
    if (rb_peek(&rb, &data)) {
        printf("\nPeek (khong xoa): 0x%02X\n", data);
        printf("  ");
        rb_print(&rb);
    }
}


/*
 * =============================================================================
 * PHAN 3: RING BUFFER VOI CON TRO
 * =============================================================================
 *
 * Thay vi dung index, co the dung con tro
 * Hieu suat tot hon tren mot so MCU
 *
 * =============================================================================
 */


typedef struct {
    uint8_t *buffer;        /* Con tro toi buffer */
    uint8_t *buffer_end;    /* Con tro toi cuoi buffer */
    volatile uint8_t *head; /* Vi tri ghi */
    volatile uint8_t *tail; /* Vi tri doc */
    uint16_t size;
} RingBufferPtr;


void rbp_init(RingBufferPtr *rb, uint8_t *buf, uint16_t size) {
    rb->buffer = buf;
    rb->buffer_end = buf + size;
    rb->head = buf;
    rb->tail = buf;
    rb->size = size;
}


bool rbp_is_empty(RingBufferPtr *rb) {
    return (rb->head == rb->tail);
}


bool rbp_is_full(RingBufferPtr *rb) {
    uint8_t *next = (uint8_t*)rb->head + 1;
    if (next >= rb->buffer_end) {
        next = rb->buffer;
    }
    return (next == rb->tail);
}


bool rbp_push(RingBufferPtr *rb, uint8_t data) {
    if (rbp_is_full(rb)) {
        return false;
    }

    *(uint8_t*)rb->head = data;

    uint8_t *next = (uint8_t*)rb->head + 1;
    if (next >= rb->buffer_end) {
        next = rb->buffer;  /* Wrap around */
    }
    rb->head = next;

    return true;
}


bool rbp_pop(RingBufferPtr *rb, uint8_t *data) {
    if (rbp_is_empty(rb)) {
        return false;
    }

    *data = *(uint8_t*)rb->tail;

    uint8_t *next = (uint8_t*)rb->tail + 1;
    if (next >= rb->buffer_end) {
        next = rb->buffer;  /* Wrap around */
    }
    rb->tail = next;

    return true;
}


void demo_pointer_ring_buffer() {
    printf("\n=== RING BUFFER VOI CON TRO ===\n");

    uint8_t memory[32];
    RingBufferPtr rb;

    rbp_init(&rb, memory, 32);

    printf("Buffer: %p - %p (size=%d)\n",
           (void*)rb.buffer, (void*)rb.buffer_end, rb.size);

    /* Push */
    printf("\nPush 10 ky tu 'A' -> 'J':\n");
    for (int i = 0; i < 10; i++) {
        rbp_push(&rb, 'A' + i);
    }

    /* Pop va in */
    printf("Pop va in: ");
    uint8_t ch;
    while (rbp_pop(&rb, &ch)) {
        printf("%c ", ch);
    }
    printf("\n");
}


/*
 * =============================================================================
 * PHAN 4: UNG DUNG - UART RX BUFFER
 * =============================================================================
 */


/* UART RX Buffer */
static RingBuffer uart_rx_buffer;


/* Mo phong ham xu ly ngat UART */
void UART_RX_IRQHandler(uint8_t received_byte) {
    /* Goi trong ISR - them du lieu vao buffer */
    rb_push(&uart_rx_buffer, received_byte);
}


/* Doc 1 byte tu buffer (goi trong main loop) */
bool UART_Read(uint8_t *data) {
    return rb_pop(&uart_rx_buffer, data);
}


/* Doc nhieu byte */
uint16_t UART_Read_Multiple(uint8_t *data, uint16_t max_len) {
    uint16_t count = 0;
    uint8_t byte;

    while (count < max_len && rb_pop(&uart_rx_buffer, &byte)) {
        data[count++] = byte;
    }
    return count;
}


/* Kiem tra co du lieu */
bool UART_Available(void) {
    return !rb_is_empty(&uart_rx_buffer);
}


void demo_uart_buffer() {
    printf("\n=== UNG DUNG: UART RX BUFFER ===\n");

    rb_init(&uart_rx_buffer);

    /* Mo phong nhan du lieu tu UART */
    printf("Mo phong UART nhan 'Hello\\n':\n");
    const char *msg = "Hello\n";
    for (int i = 0; msg[i]; i++) {
        UART_RX_IRQHandler(msg[i]);     /* Goi ISR */
    }

    printf("  Buffer sau khi nhan: ");
    rb_print(&uart_rx_buffer);

    /* Main loop doc du lieu */
    printf("\nMain loop doc du lieu:\n  Received: ");
    uint8_t byte;
    while (UART_Read(&byte)) {
        if (byte == '\n') {
            printf("\\n");
        } else {
            printf("%c", byte);
        }
    }
    printf("\n");
}


/*
 * =============================================================================
 * PHAN 5: UNG DUNG - SENSOR DATA BUFFER
 * =============================================================================
 */


typedef struct {
    uint32_t timestamp;
    int16_t temperature;
    uint16_t humidity;
} SensorData;


#define SENSOR_BUFFER_SIZE  8

typedef struct {
    SensorData buffer[SENSOR_BUFFER_SIZE];
    volatile uint8_t head;
    volatile uint8_t tail;
} SensorRingBuffer;


SensorRingBuffer sensor_buffer;


void sensor_buffer_init(void) {
    sensor_buffer.head = 0;
    sensor_buffer.tail = 0;
}


bool sensor_buffer_push(const SensorData *data) {
    uint8_t next = (sensor_buffer.head + 1) % SENSOR_BUFFER_SIZE;
    if (next == sensor_buffer.tail) {
        return false;   /* Day */
    }

    sensor_buffer.buffer[sensor_buffer.head] = *data;
    sensor_buffer.head = next;
    return true;
}


bool sensor_buffer_pop(SensorData *data) {
    if (sensor_buffer.head == sensor_buffer.tail) {
        return false;   /* Rong */
    }

    *data = sensor_buffer.buffer[sensor_buffer.tail];
    sensor_buffer.tail = (sensor_buffer.tail + 1) % SENSOR_BUFFER_SIZE;
    return true;
}


void demo_sensor_buffer() {
    printf("\n=== UNG DUNG: SENSOR DATA BUFFER ===\n");

    sensor_buffer_init();

    /* Mo phong doc sensor dinh ky */
    printf("Luu 5 lan doc sensor:\n");
    for (int i = 0; i < 5; i++) {
        SensorData data = {
            .timestamp = 1000 + i * 100,
            .temperature = 250 + i * 5,     /* 25.0 - 27.0 C */
            .humidity = 600 + i * 10        /* 60.0 - 64.0 % */
        };
        sensor_buffer_push(&data);
        printf("  Push: ts=%u, temp=%.1f, hum=%.1f\n",
               data.timestamp,
               data.temperature / 10.0,
               data.humidity / 10.0);
    }

    /* Xu ly du lieu */
    printf("\nXu ly du lieu:\n");
    SensorData reading;
    while (sensor_buffer_pop(&reading)) {
        printf("  Process: ts=%u, temp=%.1f C, hum=%.1f %%\n",
               reading.timestamp,
               reading.temperature / 10.0,
               reading.humidity / 10.0);
    }
}


/*
 * =============================================================================
 * PHAN 6: THREAD-SAFE RING BUFFER
 * =============================================================================
 *
 * Trong thuc te, can xu ly truong hop:
 * - ISR ghi vao buffer
 * - Main loop doc tu buffer
 *
 * Cach 1: Disable interrupt khi doc/ghi
 * Cach 2: Dung atomic operation
 * Cach 3: Single-producer single-consumer (khong can lock)
 *
 * =============================================================================
 */


/* Vi du minh hoa - trong thuc te phai dung cac ham cua MCU */
#define ENTER_CRITICAL()    /* __disable_irq() */
#define EXIT_CRITICAL()     /* __enable_irq() */


bool rb_push_safe(RingBuffer *rb, uint8_t data) {
    bool result;

    ENTER_CRITICAL();
    result = rb_push(rb, data);
    EXIT_CRITICAL();

    return result;
}


bool rb_pop_safe(RingBuffer *rb, uint8_t *data) {
    bool result;

    ENTER_CRITICAL();
    result = rb_pop(rb, data);
    EXIT_CRITICAL();

    return result;
}


void demo_thread_safety() {
    printf("\n=== THREAD SAFETY ===\n\n");

    printf("Trong Embedded:\n");
    printf("  - ISR ghi vao buffer: rb_push() trong ISR\n");
    printf("  - Main doc tu buffer: rb_pop() trong main loop\n\n");

    printf("Cach bao ve:\n");
    printf("  1. Disable interrupt: __disable_irq() / __enable_irq()\n");
    printf("  2. Atomic operations (tren MCU ho tro)\n");
    printf("  3. Single-producer single-consumer pattern\n\n");

    printf("Voi SPSC pattern, ring buffer an toan ma khong can lock!\n");
}


/*
 * =============================================================================
 * PHAN 7: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Implement ring buffer cho kieu int16_t
 *
 * Bai 2: Them ham rb_peek_at(index) de xem phan tu tai vi tri bat ky
 *
 * Bai 3: Implement ring buffer voi kich thuoc la luy thua 2
 *        (dung phep AND thay vi MOD de tang hieu suat)
 *
 * Bai 4: Implement double buffer (ping-pong buffer)
 *        Mot buffer ghi, mot buffer doc, swap khi day
 *
 * =============================================================================
 */


/* Bai tap mau: Ring buffer voi kich thuoc luy thua 2 */
#define FAST_BUFFER_SIZE    16  /* Phai la luy thua 2 */
#define FAST_BUFFER_MASK    (FAST_BUFFER_SIZE - 1)

typedef struct {
    uint8_t buffer[FAST_BUFFER_SIZE];
    volatile uint8_t head;
    volatile uint8_t tail;
} FastRingBuffer;


bool fast_rb_push(FastRingBuffer *rb, uint8_t data) {
    uint8_t next = (rb->head + 1) & FAST_BUFFER_MASK;  /* Nhanh hon % */
    if (next == rb->tail) return false;

    rb->buffer[rb->head] = data;
    rb->head = next;
    return true;
}


bool fast_rb_pop(FastRingBuffer *rb, uint8_t *data) {
    if (rb->head == rb->tail) return false;

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) & FAST_BUFFER_MASK;  /* Nhanh hon % */
    return true;
}


int main() {
    printf("*************************************************************\n");
    printf("*           BAI 14: RING BUFFER (CIRCULAR BUFFER)           *\n");
    printf("*************************************************************\n");

    demo_basic_ring_buffer();
    demo_pointer_ring_buffer();
    demo_uart_buffer();
    demo_sensor_buffer();
    demo_thread_safety();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. Ring buffer: mang vong, FIFO, kich thuoc co dinh\n");
    printf("2. head: vi tri ghi, tail: vi tri doc\n");
    printf("3. Wrap around: index = (index + 1) %% SIZE\n");
    printf("4. Ung dung: UART buffer, sensor data, event queue\n");
    printf("5. Toi uu: dung SIZE la luy thua 2, thay %% bang &\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai14_Ring_Buffer.c -o Bai14.exe
 *    Bai14.exe
 *
 * Linux/Mac:
 *    gcc Bai14_Ring_Buffer.c -o Bai14
 *    ./Bai14
 *
 * =============================================================================
 */
