/* options: -std=gnu11 */
/* GNU C: attributes may come among a pointer's qualifiers, as in the kernel's void * __must_check ERR_PTR(long): they go with that pointer, in order. */
void * __attribute__((warn_unused_result)) err_ptr(long error);
char *const __attribute__((aligned(8))) __attribute__((unused)) volatile p, **q;
int * __attribute__((noderef, address_space(1))) * r;
long * __attribute__((unused)) const __attribute__((aligned(16))) s;   /* split by a qualifier */
int n = sizeof(char * __attribute__((may_alias)));
