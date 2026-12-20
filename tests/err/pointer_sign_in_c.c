/* expect: argument 1 of 'take' mixes pointers to different types */
/* In C, char and unsigned char are two types, and so are what pointers to them point to. */
void take(char *);
unsigned char *puc;
void f(void) { take(puc); }
