/* expect: 'a' is declared as an array of arrays of unknown size, which C doesn't allow */
struct S { int n; int a[][]; };         /* a flexible array member's elements too */
