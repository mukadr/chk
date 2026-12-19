/* expect: '!=' compares pointers to different types */
int f(void *p, int (*fp)(void))
{
    return p != fp;     /* a void * points to objects, not functions */
}
