/* options: -std=gnu11 */
/* expect: the assignment mixes pointers to different types */
/* int and long are two types, not one type in two signednesses, whatever their sizes. */
int *pi;
long *pl;
void f(void) { pi = pl; }
