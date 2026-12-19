/* expect: '=' can't change a struct with a const member, 'k' */
struct R { struct { const int k; } e[2]; } r1, r2;
void g(void) { r1 = r2; }       /* held in an array still counts */
