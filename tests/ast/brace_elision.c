/* A brace list fills its object item by item; an aggregate's braces may be left out, and an item that is
   no brace list then fills the next scalar. Each init node's type is the object it fills. */
struct P { int x, y; };
struct Q { struct P p; int a[2]; };
union U { double d; int i; };
struct B { int a : 3; int : 2; int b : 3; };

struct Q q = { 1, 2, 3, 4 };            /* p.x, p.y, a[0], a[1] */
struct Q r = { { 1, 2 }, 3, 4 };        /* p with braces, a without */
struct Q t = { 1, 2, { 3 } };           /* a[1] left 0 */
int m[2][3] = { { 1 }, 4, 5, 6 };       /* m[0] with braces, m[1] without */
struct P ps[2] = { 1, 2, 3 };           /* ps[1].y left 0 */
union U u = { 1 };                      /* only the first member, a double */
struct B b = { 1, 2 };                  /* the unnamed bit-field takes nothing */
int scalar = { 7 };
char words[2][4] = { "abc", "de" };     /* a string fills a whole array */
char word[4] = { "abc" };

void f(struct P p)
{
    struct Q q2 = { p, 1, 2 };          /* a struct of the member's own type fills it whole */
    struct P *pp = (struct P []) { 1, 2, 3, 4 };

    (void) q2;
    (void) pp;
}
