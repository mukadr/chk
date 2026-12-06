/* expect: expected type, found 'T' */
/* T was declared in the block, so it is gone after the '}' */
void f(void)
{
    {
        typedef int T;
    }
}

T y;
