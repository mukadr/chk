/* A type name has a declarator with no name in it: an abstract declarator. */
typedef int T;
int (*fp)(void);
char *names[2];

int main(void)
{
    int x;

    x = sizeof (int [3]);               /* an array of 3 ints */
    x = sizeof (int *[3]);              /* an array of 3 pointers */
    x = sizeof (int (*)[3]);            /* the parentheses hold only a star: a pointer to an array */
    fp = (int (*)(void)) 0;             /* a pointer to a function */
    x = sizeof (char *(*)[2]) + sizeof (int (*)());
    x = sizeof (int (T));               /* after a '(', a type starts a parameter list: a function taking a T */
    x = sizeof (int ());                /* and so does a ')': a function with no parameter list */
    return (int) (char *(*)[2]) &names;
}

int a[sizeof (int (*)(char, T *))];     /* the dump prints a type name inside a size, too */
