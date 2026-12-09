/* An enumerator is an ordinary name: in its scope, it hides a typedef name. */
typedef int T;

int main(void)
{
    int x;

    {
        enum { T = sizeof (T) };    /* the scope starts after the value: this T is the type */

        T * x;                      /* T is the enumerator here: a multiplication, not a declaration */
    }
    {
        T * y;                      /* the enumerator is gone with its block: a declaration */

        y = &x;
    }
    return x;
}
