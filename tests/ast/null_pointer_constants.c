/* A null pointer constant is an integer constant expression of value 0, or one cast to void *. */
enum { Z };
int *p;
int (*fp)(void);

int f(void)
{
    return (p == 0) +           /* each of these compares a pointer with a null pointer constant: int */
        (0 != p) +
        (p == 0L) +
        (p == '\0') +
        (p == (1 - 1)) +
        (p == Z) +
        (p == (char) 0) +
        (p == (void *) 0) +
        (p == (void *) (1 - 1)) +
        (fp == 0) +
        (fp == (void *) 0) +    /* a function pointer too, which a void * can't be compared with */
        (p == (0 && 1 / 0));    /* 0: the division is never evaluated */
}
