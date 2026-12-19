/* expect: the value of enumerator 'A' must be an integer constant expression */
int x;
enum { A = x };
