/* expect: duplicate 'const' */
/* the qualifiers after one '*' form a list too, and C89 allows each once */
int *const const p;
