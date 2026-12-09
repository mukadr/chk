/* C99: restrict, a third qualifier, goes wherever const and volatile go. */
int *restrict p;
const char *restrict s;
int *const restrict q;                          /* with another one after the star */
int *restrict volatile const r;                 /* the dump keeps one order: const volatile restrict */
void copy(char *restrict dst, const char *restrict src, unsigned long n);
typedef int *IP;
restrict IP t;                                  /* before a typedef name: it qualifies the pointer */

int main(void)
{
    char *restrict *pp = 0;                     /* a pointer to a restrict pointer */
    return (int) sizeof (int *restrict);
}
