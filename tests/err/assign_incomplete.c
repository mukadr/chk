/* expect: '=' can't change an object of incomplete type */
struct I;
extern struct I i1, i2;
void g(void) { i1 = i2; }
