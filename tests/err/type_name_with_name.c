/* expect: expected ')', found 'x' */
/* a type name declares nothing, so it has no name */
int main(void)
{
    return sizeof (int x);
}
