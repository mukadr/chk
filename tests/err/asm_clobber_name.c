/* options: -std=gnu11 */
/* expect: expected a string literal, what 'asm' changes, found 'memory' */
/* What asm changes is named by strings, such as "memory". */
void f(void) { asm("" : : : "cc", memory); }
