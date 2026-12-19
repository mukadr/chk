/* expect: a compound literal can't have an incomplete type */
struct S;
void g(void) { (void) &(struct S) { 0 }; }
