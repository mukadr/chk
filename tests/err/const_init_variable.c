/* expect: the initialization of 'n' is not a constant, which an object of static storage duration needs */
int g;
int n = g;
