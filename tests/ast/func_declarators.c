/* A parameter list is a declarator suffix like [], so a function type can appear in any declarator.
   A func node keeps the return type: its line reads as the return type declared with the function's name. */
typedef int T;

int (*fp)(void);            /* a pointer to a function, so a var, not a func */
int x, f(int a), *g(void);  /* functions in a declarator list */
int (*fps[2])(int, char *); /* an array of pointers to functions */
int (*h(int n))[3];         /* a function returning a pointer to an array of 3 ints */
int (*k(void))(int);        /* a function returning a pointer to a function */
void (*cb)(int T);          /* the parameter T hides the type only until the ')' */
T y;                        /* so T is a type again */
typedef int F(int);         /* a typedef for a function type */
F *pf;                      /* a pointer to such a function */
F ff;                       /* a function declared through the typedef */

int main(void)
{
    int local(int), z;      /* a function declared inside a block */
    int (*p)(void);

    p = fp;
    return (*p)() + local(z);
}
