#ifndef U64_H
#define U64_H

/*
 * An unsigned integer of 64 bits. chk is C89, which has no type sure to hold
 * one, so it is kept in four parts of 16 bits, lowest first, each in an
 * unsigned long: C89 promises 32 bits there, which holds the product of two
 * parts. See ROADMAP.md, "Expression type design".
 */
struct u64 {
    unsigned long part[4];
};

struct u64 u64_zero(void);
int u64_mul_add(struct u64 *v, unsigned base, unsigned digit);
int u64_bits(struct u64 v);

#endif
