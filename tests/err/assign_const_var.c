/* expect: '=' can't change a const object */
const int ci = 1;
void g(void) { ci = 2; }
