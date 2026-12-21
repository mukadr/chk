/* expect: a cast must be to void or to a scalar type: a number or a pointer */
/* In C nothing may be cast to a union. */
union U { long l; int *p; };
long L;
void f(void) { union U u = (union U)L; }
