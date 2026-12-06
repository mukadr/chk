/* A typedef in a block is visible from its declaration to the end of that block. */
typedef int T;

void f(void)
{
    typedef char *S;
    S s;

    {
        typedef long T;     /* hides the file-scope T */
        T inner;            /* long */
        S also;             /* the enclosing block's typedef is still visible */
    }
    {
        T again;            /* the inner T is gone: int again */
    }
}

T g(void);                  /* still int at file scope */
