/* An incomplete struct may be pointed to, declared extern, or defined at file scope before its body comes. */
struct S *p;                    /* a pointer needs no size */
extern struct S e;              /* extern defines nothing */
struct S tentative;             /* a tentative definition: the body below completes it */
static struct S kept;

struct node {
    struct node *next;          /* inside its own body, a struct is pointed to */
    struct S *s;
};

struct S { int x; };
struct S after;                 /* complete from the body's '}' on */
struct S arr[2];

enum E { A, B };
enum E e2;                      /* an enum after its enumerators */

struct { int y; } anon;         /* an untagged struct is complete at its own declarators */

void f(void)
{
    extern struct late l;       /* extern needs no body, in a block too */
    struct late *lp;
}
