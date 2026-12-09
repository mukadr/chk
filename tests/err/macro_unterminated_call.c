/* expect: unterminated call to macro 'ID' */
#define ID(x) x
int i = ID(1;
