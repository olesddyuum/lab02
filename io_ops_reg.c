#include <stdint.h>
#include <stdio.h>

enum RegisterBit {
    REG_POWER = 1u << 0,
    REG_READY = 1u << 1,
    REG_ERROR = 1u << 2,
    REG_TX    = 1u << 3,
    REG_RX    = 1u << 4
};

static void print_binary8(uint8_t value) {
    for (int bit = 7; bit >= 0; --bit) {
        putchar((value & (1u << bit)) ? '1' : '0');
    }
}

static void show_reg(const char *label, uint8_t reg) {
    printf("%-16s dec=%3u  hex=0x%02X  bin=", label, reg, reg);
    print_binary8(reg);
    printf("\n");
}

int main(void) {
    /* 7.1 и 7.2: форматы и управляющие последовательности */
    int sample = 304;
    printf("304 -> dec=%d oct=%o hex=%X | addr=%p\n", sample, sample, sample, (void *)&sample);
    printf("AAA\tBBB\n");
    printf("first\rSECOND\n");
    printf("one\0two\n");
    printf("quote: \"C\" and slash: \\\n");

    /* 8: токены a+++b и b---a */
    int a = 10, b = 4;
    int r1 = a+++b; /* разбор: (a++) + b = 10 + 4 = 14, потом a=11 */
    int r2 = b---a; /* разбор: (b--) - a = 4 - 11 = -7, потом b=3 */
    printf("a+++b = %d (a=%d), b---a = %d (b=%d)\n", r1, a, r2, b);
    printf("no parens: 2 + 3 * 4 = %d | with parens: (2 + 3) * 4 = %d\n",
           2 + 3 * 4, (2 + 3) * 4);
    printf("bit vs cmp: (6 & 2 == 2) = %d | ((6 & 2) == 2) = %d\n",
           6 & 2 == 2, (6 & 2) == 2);

    /* 9: 8-битный регистр устройства */
    uint8_t reg = 0;
    show_reg("init", reg);
    reg |= REG_POWER | REG_READY;
    show_reg("set POWER+READY", reg);
    reg |= (1u << 3); /* маска через 1u << n (REG_TX) */
    show_reg("set TX (1u<<3)", reg);
    reg ^= REG_READY;
    show_reg("toggle READY", reg);
    reg &= (uint8_t)~REG_POWER;
    show_reg("clear POWER", reg);
    printf("test TX is set: %s\n", (reg & REG_TX) != 0 ? "yes" : "no");

    /* 7.3: ввод int, unsigned int и double с проверкой scanf */
    int vi = 0;
    unsigned int vu = 0;
    double vd = 0.0;
    printf("\nEnter int, unsigned int, double (e.g. -5 12 3.5): ");
    if (scanf("%d %u %lf", &vi, &vu, &vd) != 3) {
        fprintf(stderr, "Invalid input (expected 3 numbers)\n");
        return 1;
    }
    printf("Read ok: int=%d unsigned=%u double=%.2f\n", vi, vu, vd);
    return 0;
}
