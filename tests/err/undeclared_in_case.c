/* expect: 'ONE' undeclared */
int f(int x)
{
    switch (x) {
    case ONE:
        return 1;
    }
    return 0;
}
