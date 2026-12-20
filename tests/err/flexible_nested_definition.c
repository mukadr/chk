/* expect: 'in' has a type with a flexible array member, which can't be a member of a struct */
struct T { int n; struct { int m; int a[]; } in; };
