/* expect: expected '{', found 'x' */
/* ++ takes no cast: after ++(int) only a compound literal may follow */
int f(int x)
{
    return ++(int) x;
}
