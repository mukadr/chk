/* expect: member 'x' is declared twice in one struct: the first is on line 2 */
int n = sizeof (struct { int x; char x; });
