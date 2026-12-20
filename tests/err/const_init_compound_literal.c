/* expect: the initialization of a compound literal is not a constant, which an object of static storage duration needs */
int g;
int *q = (int [2]) { g, 2 };            /* the literal lives as long as the program too */
