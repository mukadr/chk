/* options: -std=gnu11 */
/* expect: expected '(', found 'goto' */
/* At file scope, asm takes no qualifiers, and there is no label to go to. */
asm goto ("" :::: out);
