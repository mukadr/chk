/* Unary & takes the address of an lvalue. */
int f(int *p);

int main(void)
{
    int x;
    int *p;
    int **pp;

    p = &x;
    pp = &p;
    p = &(x);       /* parentheses keep x an lvalue */
    *&x = 1;        /* * undoes &: *&x names x again, so it can be assigned to */
    p = &*p;        /* *p is an lvalue, so it has an address */
    f(&x);
    x = x & &x;     /* a binary & and a unary one; mixing int and pointer is a type error, found later */
    x = x&&x;       /* no space: the scanner takes && whole, a logical and */
    return 0;
}
