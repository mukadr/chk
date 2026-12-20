/* expect: the initialization of 's' is not a constant, which an object of static storage duration needs */
struct P { int x, y; } sp;
struct P s = sp;
