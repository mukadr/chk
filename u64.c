#include <stddef.h>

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

/* n, which is below 2^32. */
struct u64 u64_from(unsigned long n)
{
    struct u64 v = u64_zero();

    v.part[0] = n & PART_MASK;
    v.part[1] = (n >> PART_BITS) & PART_MASK;
    return v;
}

int u64_is_zero(struct u64 v)
{
    return v.part[0] == 0 && v.part[1] == 0 && v.part[2] == 0 && v.part[3] == 0;
}

/* Bit i of v, 0 for the lowest and 63 for the highest. */
int u64_bit(struct u64 v, int i)
{
    return (int)(v.part[i / PART_BITS] >> (i % PART_BITS)) & 1;
}

/* -1, 0 or 1 as a is below, equal to or above b, both unsigned. */
int u64_cmp(struct u64 a, struct u64 b)
{
    int i;

    for (i = 3; i >= 0; i--) {
        if (a.part[i] != b.part[i])
            return a.part[i] < b.part[i] ? -1 : 1;
    }
    return 0;
}

struct u64 u64_add(struct u64 a, struct u64 b)
{
    unsigned long carry = 0;
    int i;

    for (i = 0; i < 4; i++) {
        carry += a.part[i] + b.part[i];
        a.part[i] = carry & PART_MASK;
        carry >>= PART_BITS;
    }
    return a;
}

struct u64 u64_not(struct u64 a)
{
    int i;

    for (i = 0; i < 4; i++)
        a.part[i] = ~a.part[i] & PART_MASK;
    return a;
}

/* -a, which is ~a + 1. */
struct u64 u64_neg(struct u64 a)
{
    return u64_add(u64_not(a), u64_from(1));
}

struct u64 u64_sub(struct u64 a, struct u64 b)
{
    return u64_add(a, u64_neg(b));
}

/*
 * a * b, of the low 64 bits; *overflow, if overflow is not NULL, is set to 1
 * if the whole product needs more. A part's product is below 2^32 - 2^17, so
 * adding a part to it stays within the 32 bits of an unsigned long.
 */
struct u64 u64_mul(struct u64 a, struct u64 b, int *overflow)
{
    unsigned long r[8], t;
    struct u64 v;
    int i, j, k;

    for (i = 0; i < 8; i++)
        r[i] = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            t = a.part[i] * b.part[j];
            for (k = i + j; t != 0; k++) {
                t += r[k];
                r[k] = t & PART_MASK;
                t >>= PART_BITS;
            }
        }
    }
    for (i = 0; i < 4; i++)
        v.part[i] = r[i];
    if (overflow != NULL)
        *overflow = r[4] != 0 || r[5] != 0 || r[6] != 0 || r[7] != 0;
    return v;
}

/* a / b, both unsigned, and the remainder in *rem; b is not 0. */
struct u64 u64_div(struct u64 a, struct u64 b, struct u64 *rem)
{
    struct u64 q = u64_zero(), r = u64_zero();
    int i;

    for (i = 63; i >= 0; i--) {
        r = u64_shl(r, 1);
        r.part[0] |= (unsigned long)u64_bit(a, i);
        if (u64_cmp(r, b) >= 0) {
            r = u64_sub(r, b);
            q.part[i / PART_BITS] |= 1UL << (i % PART_BITS);
        }
    }
    *rem = r;
    return q;
}

/* a shifted left by n bits, 0 <= n < 64, the bits shifted out lost. */
struct u64 u64_shl(struct u64 a, int n)
{
    struct u64 v = u64_zero();
    int i;

    for (i = 63 - n; i >= 0; i--) {
        if (u64_bit(a, i))
            v.part[(i + n) / PART_BITS] |= 1UL << ((i + n) % PART_BITS);
    }
    return v;
}

/* a shifted right by n bits, 0 <= n < 64, with zeros shifted in. */
struct u64 u64_shr(struct u64 a, int n)
{
    struct u64 v = u64_zero();
    int i;

    for (i = n; i < 64; i++) {
        if (u64_bit(a, i))
            v.part[(i - n) / PART_BITS] |= 1UL << ((i - n) % PART_BITS);
    }
    return v;
}

struct u64 u64_and(struct u64 a, struct u64 b)
{
    int i;

    for (i = 0; i < 4; i++)
        a.part[i] &= b.part[i];
    return a;
}

struct u64 u64_or(struct u64 a, struct u64 b)
{
    int i;

    for (i = 0; i < 4; i++)
        a.part[i] |= b.part[i];
    return a;
}

struct u64 u64_xor(struct u64 a, struct u64 b)
{
    int i;

    for (i = 0; i < 4; i++)
        a.part[i] ^= b.part[i];
    return a;
}

/*
 * a cut to its low bits bits, 1 to 64, and the rest of it made what the
 * value of that width is in 64: copies of its top bit if it is signed, so
 * that a negative value stays negative, or zeros.
 */
struct u64 u64_cut(struct u64 a, int bits, int is_signed)
{
    int fill = is_signed && u64_bit(a, bits - 1);
    int i;

    for (i = bits; i < 64; i++) {
        if (fill)
            a.part[i / PART_BITS] |= 1UL << (i % PART_BITS);
        else
            a.part[i / PART_BITS] &= ~(1UL << (i % PART_BITS));
    }
    return a;
}

/*
 * v in decimal, into buf, which holds 22 characters: a minus sign and 20
 * digits, and the '\0'. A signed v with its top bit set is negative.
 */
void u64_format(struct u64 v, int is_signed, char *buf)
{
    char digits[21];
    int n = 0;
    struct u64 ten = u64_from(10), rem;

    if (is_signed && u64_bit(v, 63)) {
        *buf++ = '-';
        v = u64_neg(v);
    }
    do {
        v = u64_div(v, ten, &rem);
        digits[n++] = (char)('0' + rem.part[0]);
    } while (!u64_is_zero(v));
    while (n > 0)
        *buf++ = digits[--n];
    *buf = '\0';
}
