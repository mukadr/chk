/* options: -std=gnu11 */
/* expect: argument 1 of 'take' mixes types that don't convert to each other */
/* Nor one that would lose a qualifier, which GCC only warns about. */
typedef union { int *p; long l; } number __attribute__((transparent_union));
void take(number);
const int *fixed;
void f(void) { take(fixed); }
