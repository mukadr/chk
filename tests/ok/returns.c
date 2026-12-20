/* return gives a function returning void no value, and any other one converted as if by assignment. */
struct S { int x; } s;

void none(void)
{
    return;
}

int number(void)
{
    return 1.5;                 /* numbers convert */
}

const int *pointer(int *p)
{
    if (p == 0)
        return 0;               /* a null pointer constant */
    return p;                   /* gaining const */
}

const int qualified(void)
{
    return s.x;
}

struct S structure(void)
{
    return s;
}

const struct S const_structure(void)    /* the return type's own qualifier doesn't count */
{
    return s;
}

void *array(void)
{
    static int a[3];

    return a;
}

void falls_off(void)
{
}
