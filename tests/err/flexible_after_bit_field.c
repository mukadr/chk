/* expect: 'a' is a flexible array member, which needs a named member before it */
struct S { int : 3; int a[]; };         /* an unnamed bit-field is no named member */
