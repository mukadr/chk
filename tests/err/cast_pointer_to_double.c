/* expect: a pointer and a floating number can't be cast to each other */
int *p;
void g(void) { (double) p; }
