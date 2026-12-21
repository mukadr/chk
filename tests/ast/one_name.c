/* Each name has one list of its symbols, tags and other names together: each use means the innermost of its kind. */
struct x { int tag_outer; };
typedef struct x x;
int same_lrbxw;             /* these two have one hash: they are still two names */
long same_vscra;

int f(x *p)
{
    int before = p->tag_outer;
    {
        struct x { long tag_inner; } x;     /* the tag, then an object, hide the outer ones */

        x.tag_inner = same_vscra;
        {
            enum { x = 3 };                 /* hides the object, but not the tag */
            struct x s;

            s.tag_inner = x + same_lrbxw;
        }
        x.tag_inner = 1;
    }
    {
        x again;                            /* the typedef name again, once the block has ended */
        struct x *q = &again;

        return q->tag_outer + before + __func__[0];
    }
}

void g(void) { extern int linked; }
void h(void) { extern int linked; }         /* agrees with g's, though neither is in scope of the other */
