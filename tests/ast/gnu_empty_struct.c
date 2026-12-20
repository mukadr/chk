/* options: -std=gnu11 */
/* GNU C allows a struct or union with no members, struct S {}: a body all the same, which completes its tag. */
struct S {};
struct S s;
union U {} u;
struct T {
    struct {} none;
    int x;
};
