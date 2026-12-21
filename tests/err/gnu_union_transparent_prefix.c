/* options: -std=gnu11 */
/* expect: argument 1 of 'take' mixes types that don't convert to each other */
/* Only transparent_union makes a union transparent, not an attribute whose name begins its name. */
typedef union { int *p; long l; } number __attribute__((transparent));
void take(number);
int *plain;
void f(void) { take(plain); }
