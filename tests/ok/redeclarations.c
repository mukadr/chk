/* A name may be declared again where it has linkage: both declarations mean one object or function. */
int x;
int x;                      /* a tentative definition, then another: one x */
extern int y;
int y = 1;
int add(int a, int b);
int add(int a, int b)       /* a prototype, then the definition; the parameters are another scope */
{
    extern int z;
    extern int z;           /* extern in a block has linkage too */
    int sub(int, int);
    int sub(int, int);      /* and so does a function declared in a block */

    {
        int a = 1;          /* an inner block is a scope of its own: this a hides the parameter */
        b = a;
    }
    for (int i = 0; i < 2; i++) {
        int i = 3;          /* the for body's block is inside the header's scope, not the same one */
        b += i;
    }
    return a + b + x + y + z + sub(a, b);
}
