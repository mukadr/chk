/* expect: 'y' is not a member of 'struct P' */
struct P { int x; };
struct Q { struct P p; int y; };
struct Q q = { .p.y = 1 };              /* y is Q's, not P's */
