/* options: -std=gnu11 */
/* expect: 'u' undeclared */
/* At file scope too, an operand's expression is checked. */
asm("" : : "i"(u));
