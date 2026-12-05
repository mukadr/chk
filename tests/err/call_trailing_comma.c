/* expect: expected expression, found ')' */
int add(int a, int b) { return a + b; }

int main(void)
{
    return add(1, );
}
