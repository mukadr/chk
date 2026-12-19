/* expect: '=' can't change a union with a const member, 'k' */
union U { const int k; int m; } u1, u2;
void g(void) { u1 = u2; }
