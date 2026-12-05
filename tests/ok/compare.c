int main(void)
{
    return 1 < 2;
}

int f(void) { return 1 <= 2 == 3 >= 4; }

int g(void) { return 1 + 2 > 3 != 4 < 5 - 6; }

int h(void) { return !1 != !0; }

/* no spaces: the scanner must still pick the longest token */
int k(void) { return 1<=2>=3==4!=5<6>7; }
