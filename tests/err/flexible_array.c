/* expect: 'arr' is declared as an array of a type with a flexible array member, which C doesn't allow */
struct S { int n; int a[]; };
struct S arr[2];
