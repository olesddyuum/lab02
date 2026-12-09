#include <stdio.h>

int main(void) {
    int a[4] = {10, 20, 30, 40};

    printf("sizeof(a)    = %zu\n", sizeof(a));
    printf("sizeof(a[0]) = %zu\n", sizeof(a[0]));
    printf("count        = %zu\n", sizeof(a) / sizeof(a[0]));

    for (int i = 0; i < 4; i++) {
        printf("a[%d] = %d  addr = %p\n", i, a[i], (void *)&a[i]);
    }
    return 0;
}
