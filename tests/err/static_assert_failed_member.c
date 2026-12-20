/* expect: static assertion failed: "in a member list" */
/* An assertion among a struct's members is checked as one anywhere else. */
struct S {
    int a;
    _Static_assert(0, "in a member list");
};
