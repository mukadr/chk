/* expect: 'arr' is declared as an array of a type with a flexible array member, which C doesn't allow */
struct S { int n; int a[]; };
typedef struct S T;
T arr[2];
