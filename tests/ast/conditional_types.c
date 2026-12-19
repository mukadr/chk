/* c ? a : b has the type a and b have in common. */
struct S { int x; } s, t;
int i, *p, a3[3];
const int *cp;
volatile int *vp;
void *v;
double d;
int (*fp)(void);
int (*unknown)[];
int (*three)[3];
void g(void);

void f(void)
{
    1 ? i : d;                  /* numbers: double */
    1 ? (char) 1 : (char) 2;    /* promoted: int */
    p ? s : t;                  /* a pointer is a scalar too; two structs: struct S */
    1 ? g() : g();              /* void */
    1 ? p : 0;                  /* a pointer and a null pointer constant: int * */
    1 ? 0 : p;
    1 ? fp : 0;
    1 ? cp : (void *) 0;        /* (void *) 0 is a null pointer constant: const int * */
    1 ? cp : vp;                /* both qualifiers: const volatile int * */
    1 ? p : a3;                 /* an array is a pointer: int * */
    1 ? cp : v;                 /* an object and void: const void * */
    1 ? unknown : three;        /* the composite: int (*)[3] */
}
