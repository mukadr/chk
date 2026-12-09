/* A brace list initializes an aggregate: an init node, with one child per initializer. */
struct Point { int x, y; };

int a[3] = { 1, 2, 3 };
int m[2][2] = { { 1, 2 }, { 3, 4 } };   /* braces nest, and so do the init nodes */
int flat[2][2] = { 1, 2, 3, 4 };        /* inner braces may be left out: the dump keeps what is written */
struct Point origin = { 0, 0 };
struct Point path[2] = { { 0, 0 }, { 1, 1 } };
int scalar = { 7 };                     /* a scalar may have braces too */
char word[] = "abc", letters[] = { 'a', 'b', 'c' };

int main(void)
{
    int x = 1;
    int v[3] = { x + 1, sizeof x, (x, 2) };    /* any assignment-expression; a comma needs parentheses */
    struct Point p = { x, -x };

    return v[0] + p.y;
}
