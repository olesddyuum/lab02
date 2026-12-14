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
    printf("__STDC_VERSION__ is not defined\n");
#endif

    DEBUG_LOG("debug mode enabled");

    int CONCAT(var_, 1) = 42;
    printf("const=%zu define=%d | %s=%d\n",
           buffer_size, BUFFER_SIZE, STRINGIFY(var_1), var_1);

    printf("BAD_SQUARE(2 + 3)  = %d\n", BAD_SQUARE(2 + 3));
    printf("GOOD_SQUARE(2 + 3) = %d\n", GOOD_SQUARE(2 + 3));

    int i = 3;
    int g = GOOD_SQUARE(i++);
    printf("GOOD_SQUARE(i++)   = %d, i after = %d\n", g, i);
    return 0;
}
