/* options: -std=gnu11 */
/* expect: expected ')', found 'asm' */
/* A parameter has no name for the assembler. */
void f(int a asm("b"));
