/* expect: 'a' is a flexible array member, which needs a named member before it */
struct S { int a[]; };
