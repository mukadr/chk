/* expect: 'a' is a flexible array member, which needs a named member before it */
struct S { int n; struct { int a[]; }; };   /* the anonymous struct has none of its own */
