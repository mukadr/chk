/* expect: 'a' is declared as an array of functions, which C doesn't allow */
void f(int a[](void));                  /* checked before a parameter's array becomes a pointer */
