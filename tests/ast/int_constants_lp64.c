/* The type of an integer constant on a target whose long has 64 bits. */
/* options: --target=x86_64-linux */
void f(void)
{
    2147483647;                 /* int: every list starts with int */
    2147483648;                 /* decimal: long if long has 64 bits, long long if it has 32 */
    4294967295;                 /* the same: a decimal constant is never unsigned without u */
    0x80000000;                 /* hexadecimal: unsigned int, which comes before long */
    0x100000000;                /* too wide for 32 bits: long, or long long */
    020000000000;               /* octal, like hexadecimal: unsigned int */
    4294967295u;                /* u: the unsigned types only */
    4294967296u;                /* unsigned long, or unsigned long long */
    1l;                         /* l: long first */
    0x80000000l;                /* long if it holds it, unsigned long if not */
    1ul;
    1ll;
    0x8000000000000000;         /* the top bit of 64: unsigned long, or unsigned long long */
    18446744073709551615u;      /* the largest of all */
}
