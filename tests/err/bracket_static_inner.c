/* expect: 'm' has static or a qualifier in brackets, which only a parameter's outermost array can have */
void f(int m[2][static 3]);
