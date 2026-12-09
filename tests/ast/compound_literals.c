/* C99: a compound literal, (type) { ... }, is an unnamed object made from a brace list. */
struct P { int x, y; };
int sizes[sizeof (int[]) { 1, 2, 3 }];         /* in an array size, printed back */

int sum(int *a, int n);

int main(void)
{
    struct P p = (struct P) { 1, 2 };
    struct P *q = &(struct P) { .y = 4 };       /* an lvalue: its address can be taken */
    int n = (int[]) { 5, 6, }[1];               /* postfix operators may follow */

    (int) { 0 } = 7;                            /* even assigned to, being an object */
    n = ++(int) { 9 };                          /* ++ takes one too, though it takes no cast */
    n = (struct P) { 3, 4 }.x + q->y;
    n = sum((int[]) { 1, 2 }, 2);               /* a typical use: an array argument */
    n = sizeof (int) { 1 };                     /* the size of a compound literal, not of int */
    n = (long) (int) { 8 };                     /* a cast of one */
    return n + p.x;
}
