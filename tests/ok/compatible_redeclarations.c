/* A name with linkage may be declared again with a compatible type: the same type, or one C counts as it. */
typedef int I;
int x;
I x;                            /* a typedef name is the type it stands for */
unsigned long ul;
long unsigned int ul;           /* the same type, spelled another way */
const char *s;
char const *s;

int a[];
int a[3];                       /* an array of unknown size, and its size */

struct S *sp;
struct S *sp;

enum E { A };
enum E e;
unsigned int e;                 /* GCC's enum E is unsigned int: chk takes int or unsigned for now */

int f(int a[], void g(void), const int n);
int f(int *p, void (*h)(void), int m);      /* parameters as the function sees them, qualifiers aside */
int f(int *q, void (*k)(void), int n)
{
    return *q + n;
}

int h(void);
int h();                        /* () is no prototype: it agrees with (void) */
int k();
int k(int a, double d, long *p, char *s, unsigned u, enum E e);   /* types a call through () keeps */
int k(int b, double e, long *q, char t[], unsigned v, enum E f);  /* and arrays, as pointers */
int v(int, ...);
int v(int n, ...);
