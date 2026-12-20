/* expect: 'a' is declared as an array of arrays of unknown size, which C doesn't allow */
void f(int a[*][]);                     /* only the outermost becomes a pointer: int (*)[] is no help either */
