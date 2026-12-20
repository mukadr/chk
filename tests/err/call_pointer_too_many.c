/* expect: the function called takes 1 argument, not 2 */
int (*fp)(int);
void f(void) { (*fp)(1, 2); }
