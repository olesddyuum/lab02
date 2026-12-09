#include <stdio.h>
#include <string.h>

int main(void) {
    char s[] = "hello";

    printf("text:   %s\n", s);
    printf("sizeof: %zu\n", sizeof(s));
    printf("strlen: %zu\n", strlen(s));

    for (size_t i = 0; i < sizeof(s); i++) {
        printf("s[%zu] = %d ('%c')\n", i, (int)s[i], s[i] ? s[i] : '0');
    }
    return 0;
}
