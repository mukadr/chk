/* expect: '==' compares pointers to different types */
int (*fp)(void);
int f(void) { return fp == (void *) 1; }    /* a void * that is no null pointer constant */
