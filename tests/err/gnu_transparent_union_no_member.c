/* options: -std=gnu11 */
/* expect: argument 1 of 'take' mixes types that don't convert to each other */
/* An int is no member's type, though it would convert to the long by assignment. */
typedef union { int *p; long l; } number __attribute__((transparent_union));
void take(number);
void f(void) { take(3); }
