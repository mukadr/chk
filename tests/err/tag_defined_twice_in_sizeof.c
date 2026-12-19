/* expect: 'struct S' is defined twice in one scope: the first body is on line 2 */
struct S { int x; };
int n = sizeof (struct S { int y; });   /* a body in a type name is in the scope around it */
