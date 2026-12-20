/* expect: the initialization of 'a' is not a constant, which an object of static storage duration needs */
int g;
int a[2] = { 1, g };
