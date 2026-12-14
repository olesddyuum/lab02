#include <limits.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
    printf("char=%zu signed_char=%zu unsigned_char=%zu\n",
           sizeof(char), sizeof(signed char), sizeof(unsigned char));
    printf("short=%zu ushort=%zu int=%zu uint=%zu\n",
           sizeof(short), sizeof(unsigned short), sizeof(int), sizeof(unsigned int));
    printf("long=%zu ulong=%zu llong=%zu ullong=%zu\n",
           sizeof(long), sizeof(unsigned long), sizeof(long long), sizeof(unsigned long long));
    printf("float=%zu double=%zu ldouble=%zu void*=%zu\n",
           sizeof(float), sizeof(double), sizeof(long double), sizeof(void *));
    printf("uint8=%zu uint16=%zu uint32=%zu uint64=%zu\n",
           sizeof(uint8_t), sizeof(uint16_t), sizeof(uint32_t), sizeof(uint64_t));

    printf("\nINT_MIN=%d INT_MAX=%d UINT_MAX=%u\n", INT_MIN, INT_MAX, UINT_MAX);
    printf("UINT8_MAX=%u UINT32_MAX=%llu\n", UINT8_MAX, (unsigned long long)UINT32_MAX);

    int a = 304;
    int b = 0460;
    int c = 0x130;
    printf("\n304 check: a=%d b=%d c=%d | dec=%d oct=%o hex=%X\n", a, b, c, a, a, a);

    printf("\nPowers of 2:\n");
    unsigned long long p = 1;
    for (int i = 0; i <= 20; i++) {
        printf("2^%d = %llu\n", i, p);
        p *= 2;
    }
    printf("2^32 = %llu\n", 1ULL << 32);
    printf("2^48 = %llu\n", 1ULL << 48);
    printf("2^64 does not fit in uint64_t (max is 2^64 - 1 = %llu)\n", UINT64_MAX);
    return 0;
}
