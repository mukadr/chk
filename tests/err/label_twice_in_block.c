/* expect: label 'end' is defined twice in one function: the first is on line 4 */
void f(void)
{
end:
    ;
end:
    ;
}
