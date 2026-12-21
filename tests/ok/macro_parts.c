/* Only the first token on the right of ## joins the last one on the left. */
#define JOIN(a, b) a ## b
int xy;
int f(void)
{
    return JOIN(1 + x, y + 2);
}
