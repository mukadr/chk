/* expect: the initialization of 'p' is not a constant, which an object of static storage duration needs */
/* In C a compound literal is an object, whose value is read: no constant. */
struct P { int x, y; };
struct P p = (struct P) { 1, 2 };
