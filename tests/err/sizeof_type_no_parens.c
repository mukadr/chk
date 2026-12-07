/* expect: a type after sizeof must be in parentheses */
/* sizeof int is not C: only an expression may follow sizeof without parentheses */
int main(void)
{
    return sizeof int;
}
