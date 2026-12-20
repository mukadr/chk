/* expect: 'm' has restrict on a type that is no pointer to an object, which C doesn't allow */
struct S { restrict int m; };
