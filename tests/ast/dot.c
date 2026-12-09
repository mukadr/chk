/* s.x takes a member of a struct or union. Like [ and (, it is a postfix operator. */
typedef int T;

struct Point { int x, y; };
struct Line { struct Point a[2]; int T; };

struct Point origin(void);

int main(void)
{
    struct Point p;
    struct Line l;
    int x;

    p.x = 1;                /* a member of an lvalue is an lvalue */
    l.a[0].y = p.y;         /* left to right: y of the element a[0] of l */
    l.T = x;                /* a member's name is just a name, even a typedef's */
    x = origin().x + -p.y;  /* postfix binds tighter than unary minus */
    (p).x++;                /* parentheses make no node */
    return p . x;           /* spaces around the '.' are fine */
}
