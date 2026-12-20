/* expect: the type name is an array of a type with a flexible array member, which C doesn't allow */
struct S { int n; int a[]; };
int z = sizeof (struct S [2]);
