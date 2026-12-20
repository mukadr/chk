/* options: -std=gnu11 */
/* expect: the address of label 'out' is taken outside any function */
/* A label is a function's, so its address is too. */
void *p = &&out;
