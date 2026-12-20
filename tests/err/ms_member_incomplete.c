/* options: -fms-extensions */
/* expect: an anonymous member has incomplete type 'struct A' */
/* An anonymous member must be complete, as any member must. */
struct S {
    struct A;
};
