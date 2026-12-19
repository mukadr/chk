/* expect: '=' can't change a struct with a const member, 'z' */
struct A { struct { const int z; }; } a1, a2;   /* anonymous (C11) */
void g(void) { a1 = a2; }
