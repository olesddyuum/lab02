#include <stdio.h>

int main(void) {
    /* Раздел 5.1: сначала без инициализации */
    char raw_chars[304];
    int raw_ints[25];
    double raw_reals[25];

    printf("Uninitialized sample: char=%d int=%d double=%f\n",
           (int)raw_chars[0], raw_ints[0], raw_reals[0]);

    /* Теперь с явной инициализацией нулями */
    char chars[304] = {0};
    int integers[25] = {0};
    double reals[25] = {0};

    for (int i = 0; i < 304; i++) {
        chars[i] = (char)('A' + (i % 26));
    }
    for (int i = 0; i < 25; i++) {
        integers[i] = (i + 1) * 10;
        reals[i] = (i + 1) * 0.5;
    }

    printf("\nintegers: sizeof=%zu elem=%zu count=%zu\n",
           sizeof(integers), sizeof(integers[0]), sizeof(integers) / sizeof(integers[0]));
    for (int i = 0; i < 5; i++) {
        printf("integers[%d] = %d\n", i, integers[i]);
    }

    printf("\nreals: sizeof=%zu elem=%zu count=%zu\n",
           sizeof(reals), sizeof(reals[0]), sizeof(reals) / sizeof(reals[0]));
    for (int i = 0; i < 5; i++) {
        printf("reals[%d] = %.1f\n", i, reals[i]);
    }

    printf("\nchars: sizeof=%zu elem=%zu count=%zu (first 30 by 10):\n",
           sizeof(chars), sizeof(chars[0]), sizeof(chars) / sizeof(chars[0]));
    for (int i = 0; i < 30; i++) {
        printf("%c ", chars[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }

    /* Раздел 6: одинаковые ASCII-коды в разных типах */
    char a[] = {'M', 'A', 'I', '3', '0', '4'};
    short b[] = {'M', 'A', 'I', '3', '0', '4'};
    int c[] = {'M', 'A', 'I', '3', '0', '4'};
    unsigned long long d[] = {'M', 'A', 'I', '3', '0', '4'};

    printf("\nASCII arrays: ");
    for (size_t i = 0; i < sizeof(c) / sizeof(c[0]); i++) {
        printf("%c", (char)c[i]);
    }
    printf("\nsizeof: char[6]=%zu short[6]=%zu int[6]=%zu ull[6]=%zu\n",
           sizeof(a), sizeof(b), sizeof(c), sizeof(d));

    char str_ok[] = {'M', 'A', 'I', '3', '0', '4', '\0'};
    printf("As C-string (char with \\0): %s\n", str_ok);
    return 0;
}
