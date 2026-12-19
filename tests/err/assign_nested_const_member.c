/* expect: '=' can't change a struct with a const member, 'k' */
struct C { const int k; };
struct W { int n; struct C in; } w1, w2;
void g(void) { w1 = w2; }
