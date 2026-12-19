/* expect: '=' can't change an array */
struct S { int a[2]; } s1, s2;
void g(void) { s1.a = s2.a; }
