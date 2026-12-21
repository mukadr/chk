/* A keyword made by ## still has a name and can expand. A wide literal has none. */
#define JOIN(x, y) x ## y
#define while 17
#define L wrong
#if JOIN(wh, ile) != 17 || L'a' != 97
#error wrong expansion
#endif
int x;
