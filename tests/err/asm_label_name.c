/* options: -std=gnu11 */
/* expect: expected a string literal, the name 'asm' gives, found 'y' */
/* The name is a string literal. */
int x asm(y);
