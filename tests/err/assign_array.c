/* expect: '=' can't change an array */
int a[3], b[3];
void g(void) { a = b; }
