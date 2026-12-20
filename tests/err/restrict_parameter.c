/* expect: 'b' has restrict on a type that is no pointer to an object, which C doesn't allow */
void g(int *restrict a, int restrict b);
