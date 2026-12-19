/* A compound literal is an object of the type it names: an lvalue that keeps its qualifiers. */
struct P { int x, y; };

void g(void)
{
    int *p;
    const struct P *cp;

    p = (int [3]) { 1, 2, 3 };          /* an array, converted to a pointer as any array is */
    cp = &(const struct P) { 1, 2 };    /* the const stays, as it would on a variable */
    p = (int []) { 1, 2 };              /* no type yet: counting its elements waits for initializers */
    p = &(int) { 0 };
}
