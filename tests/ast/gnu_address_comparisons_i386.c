/* options: -std=gnu11 --target=i386-linux */
/* A pointer is 32 bits on i386: an integer cast to one keeps the low 32 bits of its value. */
enum { WRAPPED = (int *)0x100000000LL == (int *)0 };    /* 1 */
