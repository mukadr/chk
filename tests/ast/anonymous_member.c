/* A struct or union with no tag may be a member with no name: its members are the outer one's (C11). */
struct Value {
    int kind;
    union {             /* glibc's <signal.h> has one, after __extension__ */
        int i;
        long l;
    };
    struct {
        int x, y;
    };
    __extension__ union {
        char c;
    };
};
union U {
    struct { int a; };  /* in a union too */
};
