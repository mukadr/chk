/* options: -std=gnu11 */
/* GNU C's binary constants: like hex and octal ones, one too large for int may be unsigned; #if reads them too. */
int a = 0b101;                          /* 5 */
unsigned long b = 0b1111UL;             /* with a suffix */
int c = 0B11111111111111111111111111111111;     /* 32 ones: unsigned int, as hex would be, not long */
long long d = 0b10000000000000000000000000000000000000000LL;
_Static_assert(0b101 == 5 && 0B0 == 0 && 0b1111UL == 15, "values");
#if 0b110 != 6 || 0b1 + 0b1 != 2
#error "#if reads binary"
#endif
