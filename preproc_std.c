#include <stdio.h>

#define BUFFER_SIZE 304
const size_t buffer_size = 304;

#define BAD_SQUARE(x) x * x
#define GOOD_SQUARE(x) ((x) * (x))

#define STRINGIFY(x) #x
#define CONCAT(a, b) a##b

#ifdef DEBUG
#define DEBUG_LOG(msg) fprintf(stderr, "DEBUG: %s\n", msg)
#else
#define DEBUG_LOG(msg) ((void)0)
#endif

int main(void) {
#ifdef __STDC_VERSION__
    printf("__STDC_VERSION__ = %ld\n", (long)__STDC_VERSION__);
#else
    printf("__STDC_VERSION__ is not defined (C90)\n");
#endif

    DEBUG_LOG("debug mode enabled");

    int CONCAT(var_, 1) = 42;
    printf("const=%zu define=%d | %s=%d\n",
           buffer_size, BUFFER_SIZE, STRINGIFY(var_1), var_1);
    printf("BAD_SQUARE(2 + 3)  = %d\n", BAD_SQUARE(2 + 3));
    printf("GOOD_SQUARE(2 + 3) = %d\n", GOOD_SQUARE(2 + 3));

    /* 1. C99+: объявление счетчика внутри заголовка for (в C90 - ошибка) */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
    int sum = 0;
    for (int k = 1; k <= 3; ++k) {
        sum += k;
    }
    printf("C99 for-init sum = %d\n", sum);
#endif

    /* 2. C11+: проверка на этапе компиляции _Static_assert */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
    _Static_assert(sizeof(char) == 1, "char must be 1 byte");
    printf("C11 _Static_assert passed\n");
#endif

    /* 3 и 4. C23+: двоичный литерал 0b... и вывод типа auto без указания int */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
    int bin_val = 0b100110000;
    auto inferred_val = 304;
    printf("C23 binary=%d, auto inferred=%d\n", bin_val, inferred_val);
#else
    auto int old_auto_val = 304;
    printf("Pre-C23 explicit auto int=%d\n", old_auto_val);
#endif

    return 0;
}
