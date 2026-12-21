/* options: -std=gnu11 */
/* expect: the initialization of 'p' mixes pointers to different types */
/* The arrays must still be of compatible types: one of 32 chars is not one of 16. */
const char fixed[4][32];
const char (*p)[16] = fixed;
