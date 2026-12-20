/* expect: 'a' is a flexible array member, which must be the last member of its struct */
struct S { int n; int a[]; int m; };
