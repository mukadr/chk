/* expect: '=' can't change a struct with a const member, 'k' */
struct C { const int k; int m; } c1, c2;
void g(void) { c1 = c2; }       /* storing the whole would change k */
