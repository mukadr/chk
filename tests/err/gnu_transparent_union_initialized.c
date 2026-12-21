/* options: -std=gnu11 */
/* expect: the initialization of 'a' mixes types that don't convert to each other */
/* Only a parameter is transparent: an object of the union's type is initialized as any union is. */
typedef union { int *p; long l; } number __attribute__((transparent_union));
int *plain;
void f(void) { number a = plain; }
