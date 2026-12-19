/* expect: '<' compares pointers to different types, or to functions */
int f(int *p, void *q)
{
    return p < q;       /* only == lets void * meet another pointer */
}
