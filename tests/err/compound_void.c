/* expect: a compound literal can't have an incomplete type */
void g(void) { (void) (void) { 0 }; }
