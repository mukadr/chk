/* = converts its right operand to the left one's type, where C99 6.5.16.1 allows. */
struct S { int x; } s, t;
enum E { A } e;
int i, *p, a[3];
const int *cp;
const volatile int *cvp;
void *v;
const void *cv;
double d;
_Bool b;
int (*fp)(void), (*fq)(void);
int (*unknown)[], (*three)[3];
const char **ccpp;
char *const *cpcp;
char **cpp;

void f(void)
{
    i = d;                      /* numbers convert to each other */
    d = i;
    e = 5;                      /* an enum is a number */
    i = e;
    b = d;
    b = p;                      /* a _Bool takes a pointer */
    s = t;                      /* compatible structs */
    p = 0;                      /* a null pointer constant */
    p = (void *) 0;
    fp = 0;
    fp = (void *) 0;            /* even to a function pointer */
    p = a;                      /* an array is a pointer to its first element */
    cp = p;                     /* the target gains a qualifier */
    cvp = cp;
    v = p;                      /* void * with an object pointer, either way */
    p = v;
    cv = cp;
    fp = fq;
    fp = f == 0 ? fq : fp;
    unknown = three;            /* compatible: an array of unknown size and one of 3 */
    three = unknown;
    cpcp = cpp;                 /* char *const from char *: only the first level, which may gain one */
    ccpp = (const char **) cpp;
}
