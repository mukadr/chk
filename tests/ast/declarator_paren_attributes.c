/* options: -std=gnu11 */
/* GNU C: attributes after a declarator's ( go with the first pointer inside, as the kernel's (__efiapi *f)(void) has them, or with a parameter list's first parameter. */
int (__attribute__((ms_abi)) *fp)(int);             /* the first pointer inside keeps them */
void f(int (__attribute__((ms_abi)) *h)(int));      /* in a parameter too, as the kernel's __efiapi */
int (__attribute__((unused)) *a[3]);                /* the pointer, not the array */
int (__attribute__((unused)) *__attribute__((aligned(8))) q);   /* before those after its '*' */
void g(int (__attribute__((unused)) int));          /* a parameter list's first parameter's */
int (__attribute__((unused)) x);                    /* a name alone keeps none, as no type is made */
void k(int (__attribute__((unused))));             /* before an empty parameter list: they belong to nothing */
int after;                                          /* and don't reach this */
