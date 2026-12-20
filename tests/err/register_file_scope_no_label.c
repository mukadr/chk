/* options: -std=gnu11 */
/* expect: 'x' can't be declared 'register' at file scope */
/* At file scope, register needs an asm label, the register it names, even in GNU C. */
register int x;
