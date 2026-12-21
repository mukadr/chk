/* The first use puts '+' back. The next consumes '(' and expands the call. */
#define add(x) ((x) + 1)
int f(int add)
{
    return add + add(add);
}
