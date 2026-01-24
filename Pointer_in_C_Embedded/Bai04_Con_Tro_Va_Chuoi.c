/*
 * =============================================================================
 *                      BAI 4: CON TRO VA CHUOI (STRING)
 * =============================================================================
 *
 * Muc tieu:
 * - Hieu chuoi trong C la gi (mang ky tu ket thuc bang '\0')
 * - Biet cach su dung con tro voi chuoi
 * - Phan biet chuoi mang (char[]) va chuoi con tro (char*)
 * - Viet cac ham xu ly chuoi don gian bang con tro
 *
 * =============================================================================
 */

#include <stdio.h>
#include <string.h>

/*
 * =============================================================================
 * PHAN 1: CHUOI TRONG C LA GI?
 * =============================================================================
 *
 * Trong C, chuoi la MANG KY TU ket thuc bang ky tu NULL ('\0')
 *
 * Vi du:
 *    char str[] = "Hello";
 *
 *    Bo nho:
 *    +-----+-----+-----+-----+-----+-----+
 *    | 'H' | 'e' | 'l' | 'l' | 'o' | '\0'|
 *    +-----+-----+-----+-----+-----+-----+
 *      [0]   [1]   [2]   [3]   [4]   [5]
 *
 *    '\0' co ma ASCII = 0, danh dau ket thuc chuoi
 *
 * =============================================================================
 */


void demo_string_basics() {
    printf("\n=== CHUOI CO BAN ===\n");

    /* Cach 1: Khai bao mang ky tu */
    char str1[] = "Hello";

    /* Cach 2: Khai bao va khoi tao tung ky tu */
    char str2[] = {'H', 'e', 'l', 'l', 'o', '\0'};

    /* Cach 3: Khai bao voi kich thuoc co dinh */
    char str3[10] = "Hello";    /* Con lai la '\0' */

    printf("str1 = \"%s\"\n", str1);
    printf("str2 = \"%s\"\n", str2);
    printf("str3 = \"%s\"\n", str3);

    printf("\nKich thuoc:\n");
    printf("  sizeof(str1) = %zu (bao gom '\\0')\n", sizeof(str1));
    printf("  sizeof(str2) = %zu\n", sizeof(str2));
    printf("  sizeof(str3) = %zu (khai bao 10 bytes)\n", sizeof(str3));
    printf("  strlen(str1) = %zu (khong tinh '\\0')\n", strlen(str1));

    /* In tung ky tu */
    printf("\nTung ky tu cua str1:\n  ");
    for (int i = 0; i <= 5; i++) {
        printf("str1[%d] = '%c' (ASCII: %d)\n  ", i, str1[i], str1[i]);
    }
}


/*
 * =============================================================================
 * PHAN 2: CON TRO TRO TOI CHUOI
 * =============================================================================
 *
 * Giong nhu mang, ten chuoi la dia chi cua ky tu dau tien
 *
 *    char str[] = "Hello";
 *    char *p = str;       // p tro toi ky tu 'H'
 *
 * NHUNG CO SU KHAC BIET QUAN TRONG:
 *
 * 1. char str[] = "Hello";   -> Mang, NAM TREN STACK, CO THE THAY DOI
 * 2. char *p = "Hello";      -> Con tro tro toi CHUOI HANG, KHONG DUOC THAY DOI
 *
 * =============================================================================
 */


void demo_pointer_to_string() {
    printf("\n=== CON TRO TRO TOI CHUOI ===\n");

    char str[] = "Hello";       /* Mang - co the thay doi */
    char *ptr = str;            /* Con tro tro toi mang */

    printf("str = \"%s\", dia chi = %p\n", str, (void*)str);
    printf("ptr = \"%s\", dia chi = %p\n", ptr, (void*)ptr);

    /* Truy cap tung ky tu */
    printf("\nTruy cap bang con tro:\n");
    for (int i = 0; i < 5; i++) {
        printf("  *(ptr + %d) = '%c' = ptr[%d]\n", i, *(ptr + i), i, ptr[i]);
    }

    /* Thay doi qua con tro - DUOC phep vi str la mang */
    *ptr = 'J';         /* Thay H thanh J */
    *(ptr + 1) = 'a';   /* Thay e thanh a */

    printf("\nSau khi thay doi qua con tro:\n");
    printf("  str = \"%s\"\n", str);
}


void demo_string_literal() {
    printf("\n=== CHUOI HANG (STRING LITERAL) ===\n");

    /*
     * QUAN TRONG: Day la chuoi HANG (literal), nam trong vung nho READ-ONLY
     * KHONG DUOC thay doi noi dung!
     */
    char *literal = "Hello";    /* Tro toi chuoi hang */

    printf("literal = \"%s\"\n", literal);
    printf("Dia chi chuoi literal: %p\n", (void*)literal);

    /*
     * LOI: Thay doi chuoi hang se gay UNDEFINED BEHAVIOR
     * (Co the crash hoac khong, tuy he thong)
     */
    // literal[0] = 'J';    /* KHONG DUOC LAM! Co the gay crash */

    printf("\nLuu y: KHONG duoc thay doi chuoi literal!\n");
    printf("Nen dung: const char *literal = \"Hello\";\n");

    /* Cach an toan: khai bao la const */
    const char *safe_literal = "World";
    printf("safe_literal = \"%s\"\n", safe_literal);
    /* safe_literal[0] = 'X';   LOI BIEN DICH - an toan hon! */
}


/*
 * =============================================================================
 * PHAN 3: DUYET CHUOI BANG CON TRO
 * =============================================================================
 *
 * Cach pho bien: tang con tro cho den khi gap '\0'
 *
 *    while (*p != '\0') {
 *        // xu ly *p
 *        p++;
 *    }
 *
 * Hoac viet gon:
 *
 *    while (*p) {      // '\0' co gia tri 0 = false
 *        // xu ly *p
 *        p++;
 *    }
 *
 * =============================================================================
 */


void demo_traverse_string() {
    printf("\n=== DUYET CHUOI BANG CON TRO ===\n");

    char str[] = "Hello World";
    char *p = str;

    printf("Cach 1: while (*p != '\\0')\n  ");
    while (*p != '\0') {
        printf("%c ", *p);
        p++;
    }
    printf("\n");

    /* Reset con tro */
    p = str;

    printf("Cach 2: while (*p) - gon hon\n  ");
    while (*p) {
        printf("%c ", *p++);    /* In roi tang */
    }
    printf("\n");
}


/*
 * =============================================================================
 * PHAN 4: CAC HAM XU LY CHUOI BANG CON TRO
 * =============================================================================
 */


/* Ham tinh do dai chuoi (tuong tu strlen) */
int my_strlen(const char *str) {
    int len = 0;
    while (*str++) {    /* Kiem tra va tang cung luc */
        len++;
    }
    return len;
}


/* Cach 2: Dung con tro tru */
int my_strlen_v2(const char *str) {
    const char *start = str;
    while (*str) {
        str++;
    }
    return str - start;     /* Khoang cach giua 2 con tro */
}


/* Ham copy chuoi (tuong tu strcpy) */
char* my_strcpy(char *dest, const char *src) {
    char *original = dest;

    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';       /* Them ky tu ket thuc */

    return original;
}


/* Cach ngan gon hon */
char* my_strcpy_v2(char *dest, const char *src) {
    char *original = dest;
    while ((*dest++ = *src++));     /* Gan va kiem tra 1 lan */
    return original;
}


/* Ham noi chuoi (tuong tu strcat) */
char* my_strcat(char *dest, const char *src) {
    char *original = dest;

    /* Di chuyen den cuoi chuoi dest */
    while (*dest) {
        dest++;
    }

    /* Copy src vao cuoi dest */
    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';

    return original;
}


/* Ham so sanh chuoi (tuong tu strcmp) */
int my_strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char*)s1 - *(unsigned char*)s2;
    /*
     * Tra ve:
     *   < 0 neu s1 < s2
     *   = 0 neu s1 == s2
     *   > 0 neu s1 > s2
     */
}


/* Ham tim ky tu trong chuoi (tuong tu strchr) */
char* my_strchr(const char *str, int c) {
    while (*str) {
        if (*str == c) {
            return (char*)str;
        }
        str++;
    }
    return (c == '\0') ? (char*)str : NULL;
}


/* Ham dem so lan xuat hien cua ky tu */
int count_char(const char *str, char c) {
    int count = 0;
    while (*str) {
        if (*str++ == c) {
            count++;
        }
    }
    return count;
}


/* Ham dao nguoc chuoi tai cho */
void reverse_string(char *str) {
    char *start = str;
    char *end = str;

    /* Tim vi tri cuoi */
    while (*end) {
        end++;
    }
    end--;  /* Lui lai 1 vi tri (bo qua '\0') */

    /* Swap cac ky tu */
    while (start < end) {
        char temp = *start;
        *start++ = *end;
        *end-- = temp;
    }
}


void demo_string_functions() {
    printf("\n=== CAC HAM XU LY CHUOI ===\n");

    char str1[] = "Hello";
    char str2[] = "World";
    char buffer[50];

    /* strlen */
    printf("my_strlen(\"%s\") = %d\n", str1, my_strlen(str1));
    printf("my_strlen_v2(\"%s\") = %d\n", str1, my_strlen_v2(str1));

    /* strcpy */
    my_strcpy(buffer, str1);
    printf("\nSau my_strcpy: buffer = \"%s\"\n", buffer);

    /* strcat */
    my_strcat(buffer, " ");
    my_strcat(buffer, str2);
    printf("Sau my_strcat: buffer = \"%s\"\n", buffer);

    /* strcmp */
    printf("\nmy_strcmp(\"abc\", \"abd\") = %d\n", my_strcmp("abc", "abd"));
    printf("my_strcmp(\"abc\", \"abc\") = %d\n", my_strcmp("abc", "abc"));
    printf("my_strcmp(\"abd\", \"abc\") = %d\n", my_strcmp("abd", "abc"));

    /* strchr */
    char *found = my_strchr(buffer, 'o');
    if (found) {
        printf("\nTim 'o' trong \"%s\": tim thay tai vi tri %ld\n",
               buffer, found - buffer);
    }

    /* count_char */
    printf("So lan xuat hien cua 'l': %d\n", count_char(buffer, 'l'));

    /* reverse */
    char rev[] = "ABCDEF";
    printf("\nTruoc reverse: \"%s\"\n", rev);
    reverse_string(rev);
    printf("Sau reverse: \"%s\"\n", rev);
}


/*
 * =============================================================================
 * PHAN 5: MANG CAC CHUOI (MANG CON TRO)
 * =============================================================================
 *
 * De luu nhieu chuoi, co the dung:
 * 1. Mang 2 chieu: char strings[3][20]
 * 2. Mang con tro: char *strings[3]
 *
 * =============================================================================
 */


void demo_array_of_strings() {
    printf("\n=== MANG CAC CHUOI ===\n");

    /* Cach 1: Mang 2 chieu - tat ca chuoi co do dai co dinh */
    char strings1[3][20] = {"Hello", "World", "C Programming"};

    /* Cach 2: Mang con tro - moi chuoi co do dai khac nhau */
    const char *strings2[] = {"Hello", "World", "C Programming"};

    printf("Cach 1: Mang 2 chieu char[3][20]\n");
    printf("  sizeof = %zu bytes\n", sizeof(strings1));
    for (int i = 0; i < 3; i++) {
        printf("  strings1[%d] = \"%s\"\n", i, strings1[i]);
    }

    printf("\nCach 2: Mang con tro char*[]\n");
    printf("  sizeof = %zu bytes (chi luu con tro)\n", sizeof(strings2));
    for (int i = 0; i < 3; i++) {
        printf("  strings2[%d] = \"%s\"\n", i, strings2[i]);
    }

    /*
     * So sanh:
     * - Mang 2 chieu: Ton nhieu bo nho nhung co the sua noi dung
     * - Mang con tro: Tiet kiem bo nho nhung chuoi literal khong sua duoc
     */
}


/*
 * =============================================================================
 * PHAN 6: UNG DUNG TRONG EMBEDDED
 * =============================================================================
 *
 * Trong Embedded, xu ly chuoi thuong dung cho:
 * - Giao tiep UART (gui/nhan lenh text)
 * - Hien thi LCD
 * - Parse du lieu tu GPS, sensor...
 *
 * =============================================================================
 */


/* Mo phong gui chuoi qua UART */
void uart_send_string(const char *str) {
    printf("UART TX: ");
    while (*str) {
        /* Thuc te: gui tung byte ra thanh ghi UART */
        printf("%c", *str++);
    }
    printf("\n");
}


/* Mo phong parse lenh AT */
int parse_at_response(const char *response, char *status) {
    /* Tim "OK" hoac "ERROR" trong response */
    const char *p = response;

    while (*p) {
        if (*p == 'O' && *(p+1) == 'K') {
            my_strcpy(status, "OK");
            return 1;
        }
        if (*p == 'E' && my_strcmp(p, "ERROR") >= 0) {
            my_strcpy(status, "ERROR");
            return 0;
        }
        p++;
    }

    my_strcpy(status, "UNKNOWN");
    return -1;
}


void demo_embedded_string() {
    printf("\n=== UNG DUNG EMBEDDED ===\n");

    /* Gui lenh qua UART */
    uart_send_string("AT+CGMI");
    uart_send_string("Hello from MCU!");

    /* Parse response */
    char status[20];
    const char *responses[] = {
        "+CGMI: Nokia\r\nOK\r\n",
        "ERROR\r\n",
        "Unknown response"
    };

    for (int i = 0; i < 3; i++) {
        int result = parse_at_response(responses[i], status);
        printf("Response: \"%s\" -> Status: %s (code: %d)\n",
               responses[i], status, result);
    }
}


/*
 * =============================================================================
 * PHAN 7: BAI TAP THUC HANH
 * =============================================================================
 *
 * Bai 1: Viet ham dem so tu trong chuoi
 *        int count_words(const char *str);
 *
 * Bai 2: Viet ham xoa khoang trang dau va cuoi chuoi
 *        void trim(char *str);
 *
 * Bai 3: Viet ham chuyen chuoi thanh chu hoa
 *        void to_upper(char *str);
 *
 * Bai 4: Viet ham tim chuoi con trong chuoi (tuong tu strstr)
 *        char* my_strstr(const char *haystack, const char *needle);
 *
 * =============================================================================
 */


int main() {
    printf("*************************************************************\n");
    printf("*             BAI 4: CON TRO VA CHUOI (STRING)              *\n");
    printf("*************************************************************\n");

    demo_string_basics();
    demo_pointer_to_string();
    demo_string_literal();
    demo_traverse_string();
    demo_string_functions();
    demo_array_of_strings();
    demo_embedded_string();

    printf("\n=============================================================\n");
    printf("KET LUAN:\n");
    printf("1. Chuoi = mang char ket thuc bang '\\0'\n");
    printf("2. char str[] = mang, co the thay doi\n");
    printf("3. char *p = \"text\" = chuoi literal, KHONG sua duoc\n");
    printf("4. Duyet chuoi: while (*p) { ... p++; }\n");
    printf("5. Trong Embedded: xu ly UART, LCD, parse data\n");
    printf("=============================================================\n");

    return 0;
}

/*
 * =============================================================================
 * HUONG DAN BIEN DICH VA CHAY:
 *
 * Windows (GCC):
 *    gcc Bai04_Con_Tro_Va_Chuoi.c -o Bai04.exe
 *    Bai04.exe
 *
 * Linux/Mac:
 *    gcc Bai04_Con_Tro_Va_Chuoi.c -o Bai04
 *    ./Bai04
 *
 * =============================================================================
 */
