/* expect: the initialization of 'q' is not a constant, which an object of static storage duration needs */
struct P { int x, y; } sp;
struct Q { struct P p; int n; };
struct Q q = { sp, 1 };                 /* sp fills q.p whole, as a value */
