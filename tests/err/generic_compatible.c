/* expect: '_Generic' has an association of a type compatible with the one on line 4 */
/* signed is int, so two associations would both match. */
int i;
int x = _Generic(i, int: 1, signed: 2);
