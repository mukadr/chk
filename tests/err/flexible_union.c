/* expect: 'a' is a flexible array member, which a union can't have */
union U { int n; int a[]; };
