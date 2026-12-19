/* Each struct or union has member names of its own. */
struct S {
    int a;
    struct T { int a; } t;      /* T's a is T's: a struct defined among the members is no member */
    int : 3;                    /* unnamed bit-fields have no name to repeat */
    int : 4;
    union {
        int b;                  /* an anonymous union's members are S's, and differ from S's own */
        struct { int c; };
    };
};

union U { int a; int b; };
struct a { int a; } a;          /* a tag, a member and a variable: three name spaces */
