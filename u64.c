#include "u64.h"

#define PART_BITS 16
#define PART_MASK 0xffffUL

struct u64 u64_zero(void)
{
    struct u64 v;
    int i;

    for (i = 0; i < 4; i++)
        v.part[i] = 0;
    return v;
}

/*
 * v = v * base + digit, as a constant's digits are read. Returns 0 if the
 * result needs more than 64 bits, and v is then not to be used. base and
 * digit are below 2^16, so no part's product overflows 32 bits.
 */
int u64_mul_add(struct u64 *v, unsigned base, unsigned digit)
{
    unsigned long carry = digit;
    int i;

    for (i = 0; i < 4; i++) {
        carry += v->part[i] * base;
        v->part[i] = carry & PART_MASK;
        carry >>= PART_BITS;
    }
    return carry == 0;
}

/* The number of bits v needs: 0 for 0, 64 for the largest value. */
int u64_bits(struct u64 v)
{
    int i, bits;
    unsigned long top;

    for (i = 3; i >= 0; i--) {
        if (v.part[i] != 0)
            break;
    }
    if (i < 0)
        return 0;
    bits = i * PART_BITS;
    for (top = v.part[i]; top != 0; top >>= 1)
        bits++;
    return bits;
}
