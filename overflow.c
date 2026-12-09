#include <stdio.h>
#include <limits.h>

int main(void) {
    unsigned int u = UINT_MAX;
    printf("unsigned max:     %u\n", u);
    printf("unsigned max + 1: %u\n", u + 1u);

    int s = INT_MAX;
    printf("signed max:       %d\n", s);
    printf("signed max + 1:   %d\n", s + 1);
    return 0;
}
