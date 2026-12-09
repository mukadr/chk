/* p->x takes a member through a pointer: it is (*p).x, and always an lvalue. */
struct Node {
    int value;
    struct Node *next;
};

struct Node *head(void);

int main(void)
{
    struct Node n, *p;
    int x;

    p = &n;
    p->value = 1;
    p->next->next = (*p).next;  /* -> chains left to right; (*p).next is the same member */
    head()->value = 2;          /* unlike f().x, an lvalue: the struct is wherever p points */
    x = -p->value;              /* -> binds tighter than unary minus */
    while (x-->0)               /* the longest token wins: x-- > 0, not x - -> 0 */
        x -= 1;
    return p[0].value + (&n)->value;
}
