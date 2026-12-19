/* expect: '~' needs an integer operand */
void f(void)
{
    ~1.5;               /* a floating number has no bits to complement */
}
