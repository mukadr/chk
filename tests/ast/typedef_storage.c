/* typedef is a storage class: it may stand anywhere among the specifiers. */
int typedef T;              /* the same as typedef int T */
const typedef char *S;      /* a qualifier first */
unsigned typedef long U, *PU;
typedef struct P { int x; } P;  /* with a struct body: the struct node comes first */

int main(void)
{
    long typedef L;         /* in a block too */
    T t;
    S s;
    U u;
    L l;

    t = 1;
    return t;
}
