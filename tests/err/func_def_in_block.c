/* expect: a function can't be defined inside another function */
int main(void)
{
    int f(void) { return 1; }
    return f();
}
