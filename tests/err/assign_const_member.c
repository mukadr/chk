/* expect: '=' can't change a const object */
struct C { const int k; } c;
void g(void) { c.k = 1; }
