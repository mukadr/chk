/* options: -std=gnu11 */
/* expect: expected ';', found 'asm' */
/* The asm label comes before a declarator's attributes, not after them. */
int x __attribute__((unused)) asm("y");
