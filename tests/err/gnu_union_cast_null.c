/* options: -std=gnu11 */
/* expect: a cast must be to void or to a scalar type: a number or a pointer */
/* Nor does a null pointer constant stand in for a pointer member: 0 is an int. */
union U { long l; int *p; };
void f(void) { union U u = (union U)0; }
