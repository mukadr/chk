/* expect: the initialization of 'i' is not a constant, which an object of static storage duration needs */
int i = 1 << 31;
