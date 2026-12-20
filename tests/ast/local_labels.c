/* options: -std=gnu11 */
/* GNU C's __label__ declares labels at the start of a block, which are that block's own: a goto in it goes there, and another block may have its own of the name. */
void f(int x)
{
    __label__ out;                      /* this block's own label */
    if (x)
        goto out;
    x++;
out:
    {
        __label__ a, b;                 /* several, in one declaration */
        goto b;
    a:
    b:
        ;
    }
    { __label__ again; again: if (--x) goto again; }
    { __label__ again; again: if (++x) goto again; }    /* another block's again */
    x = ({ __label__ here; here: x; }) + ({ __label__ here; here: 1; });   /* as the kernel's _THIS_IP_ */
}
void g(int x)
{
done:                                   /* the function's done */
    {
        __label__ done;
        if (x)
            goto done;                  /* this block's done */
    done:
        ;
    }
    goto done;                          /* the function's again */
}
void h(void)
{
    __label__ out;
    {
        __label__ out;                  /* an inner block's own, though the outer one declares it too */
    out:
        ;
    }
out:
    ;
}
