/* expect: 'g' is declared as a function returning an array, which C doesn't allow */
typedef int A[2];
A g(void)
{
}
