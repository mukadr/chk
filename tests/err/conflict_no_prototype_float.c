/* expect: 'f' is declared again with another type: the first is on line 2 */
int f(float x);
int f();                        /* either order: a float is passed as a double */
