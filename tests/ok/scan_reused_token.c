/* The spliced name is one token. Its spelling and flags must stay with it. */
#define ADD(x) ((x) + 1)
int f(int value)
{
    return A\
DD(value) + ADD(2);
}
