/* options: -std=gnu11 */
/* expect: expected identifier, a label 'asm goto' may jump to, found ')' */
/* Its list of labels can't be empty. */
void f(void) { asm goto ("" :::: ); out: ; }
