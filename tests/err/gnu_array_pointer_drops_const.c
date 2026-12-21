/* options: -std=gnu11 */
/* expect: the initialization of 'p' drops the 'const' of what the pointer points to */
/* The elements' const is the array's, which a conversion may add but not drop: GCC warns. */
const char fixed[4][32];
char (*p)[32] = fixed;
