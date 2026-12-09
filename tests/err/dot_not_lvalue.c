/* expect: lvalue required as left operand of assignment */
/* the struct a function returns is not an object, so its member is not one either */
struct Point { int x, y; };
struct Point origin(void);

int main(void)
{
    origin().x = 1;
    return 0;
}
