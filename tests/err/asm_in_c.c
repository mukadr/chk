/* expect: 'asm' undeclared */
/* C has no asm: there, it is a name like any other. */
void f(void) { asm("nop"); }
