/* expect: a compound literal can't have a function type */
int f(void);
void g(void) { (void) (int (void)) { 0 }; }
