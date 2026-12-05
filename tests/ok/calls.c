int add(int a, int b) { return a + b; }

int zero(void) { return 0; }

int main(void)
{
    int x;

    zero();
    x = add(1, 2);
    x = add(add(1, 2), zero() * 3);
    x = add(x = 1, -x);
    (add)(1, 2);
    return add(1, 2) + 1;
}

/* grammatically a call; that 1 is not a function is a semantic error */
int odd(void) { return (1)(2); }
