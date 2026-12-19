/* expect: lvalue required as left operand of assignment */
void g(int i) { (long) i = 1; }
