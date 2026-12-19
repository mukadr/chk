/* expect: '==' compares pointers to different types */
int (*fp)(void);
int f(void) { return fp == (const void *) 0; }  /* only a cast to void * itself makes one */
