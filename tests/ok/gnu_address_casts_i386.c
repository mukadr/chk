/* options: -std=gnu11 --target=i386-linux */
/* On i386 an int is as wide as a pointer. */
int x;
static int i = (int)&x;
static unsigned long u = (unsigned long)&x;
