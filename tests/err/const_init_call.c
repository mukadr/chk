/* expect: the initialization of 'c' is not a constant, which an object of static storage duration needs */
int f(void);
int c = f();
