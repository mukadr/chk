/* options: -std=gnu11 */
/* expect: argument 1 of 'take' mixes types that don't convert to each other */
/* Without the attribute a union parameter takes only a union. */
typedef union { int *p; long l; } number;
void take(number);
int *plain;
void f(void) { take(plain); }
