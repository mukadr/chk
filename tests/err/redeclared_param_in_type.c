/* expect: 'a' is declared twice in one scope: the first is on line 2 */
int (*fp)(int a, int a);        /* a parameter list inside a type is a scope too */
