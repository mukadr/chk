/* expect: '=' can't change a const object */
const struct P { int m; } cs = { 0 };
void g(void) { cs.m = 1; }      /* a member of a const struct is const */
