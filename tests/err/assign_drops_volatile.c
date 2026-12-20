/* expect: the assignment drops the 'volatile' of what the pointer points to */
const int *cp;
const volatile int *cvp;
void f(void) { cp = cvp; }      /* it keeps const but drops volatile */
