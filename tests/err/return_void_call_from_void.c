/* expect: 'return' with a value, in 'f', which returns void */
void g(void);
void f(void)
{
    return g();                 /* even a void one */
}
