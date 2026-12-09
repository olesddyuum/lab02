#include <stdio.h>

int main(void) {
    int x = 10;
    int *p = &x;

    printf("x = %d\n", x);
    printf("address of x = %p\n", (void *)p);
    printf("value via p  = %d\n", *p);

    *p = 42;
    printf("x after *p = 42 -> %d\n", x);
    return 0;
}
