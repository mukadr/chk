/* expect: a for header declares the tag 'struct S', but may declare only objects */
void f(void)
{
    for (struct S *p = 0; ;)            /* no S in scope: this declares one */
        break;
}
