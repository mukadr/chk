/* expect: expected identifier, found '1' */
/* a member's name must follow '->' */
struct Node { int value; };

int main(void)
{
    struct Node *p;

    return p->1;
}
