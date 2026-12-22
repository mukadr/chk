/* expect: 'missing' undeclared */
/* expect: 'missing' undeclared */
/* expect: '.' needs a struct or union on its left */
/* expect: 'none' is not a member of 'struct S' */
/* expect: '*' needs arithmetic operands */
/* expect: lvalue required as left operand of assignment */
/* expect: 'f' takes 1 argument, not 2 */
/* expect: argument 1 of 'f' makes an integer from a pointer */
/* expect: 'also_missing' undeclared */
/* expect: what is called is not a function */
/* expect: what is called is not a function */
/* expect: is too large for any type */
/* expect: is too large for any type */
/* expect: division by zero in a constant expression */
/* expect: a cast needs a scalar operand */
/* chk goes on after an error in an expression: it has no type, and what it is an operand of says nothing about it */
struct S { int m; } s;
int f(int a);
int *p;
int expressions(int a)
{
    /* an undeclared name is reported once in a function, and what uses it not at all */
    a = missing + 1;
    missing->m[missing] = *missing(2);
    if (missing && !missing)
        return &missing;
    /* only the innermost error */
    a = -(a.m + 1) * 2;
    p = s.none->next;
    s = (s * 2) + 1;
    a + 1 = 2;
    /* both operands, and every argument */
    f(1, 2) + f(p);
    f(also_missing)(3);
    a(4);
    a = 99999999999999999999999 + (1 << 99999999999999999999999 > 0);
    /* the value of a constant with an error isn't known, so it isn't used twice, and doesn't fail */
    switch (a) {
    case 0:
    case 1 / 0:
        break;
    }
    a = (int)s + 1;
    return a;
}
int another(void) { return missing; }
