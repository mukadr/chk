/* expect: member 'a' is declared twice in one struct: the first is on line 4 */
struct S {
    union {
        int a;
    };
    struct {
        int b;
        int a;                  /* two anonymous members: their names meet in S */
    };
};
