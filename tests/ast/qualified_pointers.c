/* Qualifiers after a '*' qualify that pointer, not what it points to. */
const char *s;              /* a pointer to const char: s itself can change */
char *const cp;             /* a const pointer to char */
const char *const ccp;      /* both */
int *volatile *const vpp;   /* a const pointer to a volatile pointer to int */
char *const volatile cv;    /* both qualifiers on one pointer */
int *const a[3];            /* an array of const pointers */
int (*const fp)(void);      /* a const pointer to a function */
int (*const pa)[3];         /* a const pointer to an array */

void f(char *const argv[], const int *volatile);

int main(void)
{
    char c;

    c = **(char *const *) 0;
    return sizeof (int *const) + (int) (const char *) 0 + c;
}
