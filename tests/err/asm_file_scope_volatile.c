/* options: -std=gnu11 */
/* expect: expected '(', found 'volatile' */
/* At file scope, asm takes no qualifiers, as GCC's doesn't. */
asm volatile("nop");
