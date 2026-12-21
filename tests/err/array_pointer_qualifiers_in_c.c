/* expect: argument 1 of 'take' mixes pointers to different types */
/* In C an array is no qualified type, so a char (*)[32] and a const char (*)[32] point to types that are not compatible (C99 6.7.3p8), as GCC has it with -pedantic-errors. */
char names[4][32];
void take(const char (*s)[32]);
void f(void) { take(names); }
