/* expect: 's' has a type with a flexible array member, which can't be a member of a struct */
struct S { int n; int a[]; };
struct T { int m; struct S s; };        /* last or not */
