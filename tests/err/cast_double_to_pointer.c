/* expect: a pointer and a floating number can't be cast to each other */
double d;
void g(void) { (int *) d; }
