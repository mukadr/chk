/* A flexible array member goes last in a struct, after a named member; such a struct may be an object or a union's member, but no struct's member or array's element. */
struct S { int n; int a[]; };
struct V { int n; int a[][2]; };        /* its elements are complete: int [2] */
struct W { struct { int n; }; char c[]; };  /* an anonymous struct's members are W's */
struct X { int (*f)(void); };           /* a pointer to a function is a member like any */
union U { struct S s; int m; };         /* a union may hold one */
struct S x;
struct S *p;
struct S *table[2];                     /* an array of pointers to one */
int z = sizeof (struct S);
