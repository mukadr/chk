/* expect: the initialization of 'p' has more items than the object takes */
struct P { int x, y; };
struct P p = { .y = 1, 2 };             /* 2 would go after y */
