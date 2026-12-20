/* expect: the initialization of 'p' has more items than the object takes */
struct P { int x, y; };
struct P p = { 1, 2, 3 };
