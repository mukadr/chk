/* options: -std=gnu11 */
/* expect: is a flexible array member, which must be the last member of its struct */
/* A flexible array member itself must still be last. */
struct S { int n; int a[]; int m; };
