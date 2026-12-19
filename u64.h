#ifndef U64_H
#define U64_H

/*
 * An unsigned integer of 64 bits. chk is C89, which has no type sure to hold
 * one, so it is kept in four parts of 16 bits, lowest first, each in an
 * unsigned long: C89 promises 32 bits there, which holds the product of two
 * parts. Arithmetic wraps, as C's unsigned arithmetic does, so a signed value
 * is its two's complement; what overflows is the caller's to judge. See
 * ROADMAP.md, "Expression type design" and "Constant expression design".
 */
struct u64 {
    unsigned long part[4];
};

struct u64 u64_zero(void);
struct u64 u64_from(unsigned long n);
int u64_mul_add(struct u64 *v, unsigned base, unsigned digit);
int u64_bits(struct u64 v);
int u64_is_zero(struct u64 v);
int u64_bit(struct u64 v, int i);
int u64_cmp(struct u64 a, struct u64 b);
struct u64 u64_add(struct u64 a, struct u64 b);
struct u64 u64_sub(struct u64 a, struct u64 b);
struct u64 u64_neg(struct u64 a);
struct u64 u64_mul(struct u64 a, struct u64 b, int *overflow);
struct u64 u64_div(struct u64 a, struct u64 b, struct u64 *rem);
struct u64 u64_shl(struct u64 a, int n);
struct u64 u64_shr(struct u64 a, int n);
struct u64 u64_and(struct u64 a, struct u64 b);
struct u64 u64_or(struct u64 a, struct u64 b);
struct u64 u64_xor(struct u64 a, struct u64 b);
struct u64 u64_not(struct u64 a);
struct u64 u64_cut(struct u64 a, int bits, int is_signed);
void u64_format(struct u64 v, int is_signed, char *buf);

#endif
