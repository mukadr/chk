/* expect: '.' needs a struct or union on its left */
int f(int i)
{
    return i.x;
}
