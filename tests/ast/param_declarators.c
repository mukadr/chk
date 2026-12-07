/* A parameter has a full declarator, and its name is optional. */
typedef int T;

int main(int argc, char *argv[]);
void sort(int *base, int n, int (*cmp)(int, int));
void grid(int m[][3], int [3]);         /* the name may be left out of any declarator */
void apply(void (*)(int), int (*)[2]);
void g(int (x));                        /* parentheses around a name: an int named x */
void h(int (T));                        /* T is a type, so a function taking a T, not an int named T */
void k(int (*f)(T T), T y);             /* the inner list's T is gone at its ')', so T y is a type again */

int main(int argc, char *argv[])
{
    return argv[argc - 1][0];
}
