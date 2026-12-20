/* expect: a for header declares the tag 'struct S', but may declare only objects */
void f(void)
{
    for (struct S { int x; } s; ;)
        break;
}
