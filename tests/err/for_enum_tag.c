/* expect: a for header declares the tag 'enum E', but may declare only objects */
void f(void)
{
    for (enum E { B } e = B; ;)         /* the tag comes first, then B */
        break;
}
