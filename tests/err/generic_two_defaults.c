/* expect: '_Generic' has a second default, after the one on line 4 */
/* One default at most. */
int i;
int x = _Generic(i, int: 1, default: 2,
                 default: 3);
