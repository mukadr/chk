/* expect: the type name is an array of arrays of unknown size, which C doesn't allow */
int z = sizeof (int (*)[][]);
