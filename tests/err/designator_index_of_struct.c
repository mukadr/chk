/* expect: an index designator needs an array */
struct P { int x, y; };
struct P p = { [0] = 1 };
