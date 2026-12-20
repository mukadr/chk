/* expect: 'u' has a type with a flexible array member, which can't be a member of a struct */
struct S { int n; int a[]; };
union U { struct S s; };
struct T { int m; union U u; };         /* a union holding one counts too */
