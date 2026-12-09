/* expect: macro 'MAX' takes 2 arguments, but 3 were given */
#define MAX(a, b) ((a) > (b) ? (a) : (b))
int m = MAX(1, 2, 3);
