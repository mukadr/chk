/* The same wrap at the top of unsigned long long in #if and the semantic walk. */
#define TOP (1ULL << 63)
#if TOP + TOP != 0 || (TOP >> 63) != 1
#error wrong preprocessor arithmetic
#endif
int wrap[TOP + TOP == 0 ? 1 : -1];
int shift[(TOP >> 63) == 1 ? 1 : -1];
