/* void is no object's type but where C lets an object of it go undefined, and a function may return a pointer to an array or a function. */
typedef void V;
extern void ev;                         /* a declaration only */
void tv;                                /* a tentative definition of external linkage, which GCC accepts */
const V cv;
int (*fa(void))[3];                     /* a function returning a pointer to an array */
int (*ff(void))(void);                  /* and one returning a pointer to a function */
int (*table[3])(void);                  /* an array of pointers to functions */
void *vp;
int s = sizeof (int (*)[3]);

void f(void)
{
    extern void ev;
    int (*(*p)(void))[2] = 0;           /* a pointer to a function returning a pointer to an array */
    void *q = &*vp;                     /* &*vp is vp: no void lvalue is needed */

    (void) p;
    (void) q;
}
