/* expect: 's' has a type with a flexible array member, which can't be a member of a struct */
struct T { int n; struct S { int m; int a[]; } s; };    /* S is defined here, in T's body */
