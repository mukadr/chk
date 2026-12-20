/* options: -std=gnu11 */
/* expect: label 'nowhere' is not defined in this function */
/* A label it lists must be in the function, as a goto's must. */
void f(void) { asm goto ("" :::: nowhere); out: ; }
