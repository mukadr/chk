/* offsetof's member is a path into the struct: each name links to its field. */
struct P { int x, y; };
struct T {
    int n;
    struct P pts[4];
    union { long l; double d; } u;
    struct { char tag; };           /* anonymous (C11): tag is T's member */
    int w : 3;
};

unsigned long offsets[] = {
    __builtin_offsetof(struct T, pts[2].y),     /* a member of an element of a member */
    __builtin_offsetof(struct T, u.d),
    __builtin_offsetof(struct T, tag),
    __builtin_offsetof(struct T, pts[1])        /* the path may end at an element */
};
