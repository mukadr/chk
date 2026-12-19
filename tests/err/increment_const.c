/* expect: '++' can't change a const object */
const int *cp;
void g(void) { (*cp)++; }
