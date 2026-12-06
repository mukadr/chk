/* * in declarators. The dump spells each one the way C declares it. */
int *p;
int **pp;                   /* a pointer to a pointer to int */
void *any;                  /* a pointer to void is fine */
int*q;                      /* the spacing around * doesn't matter */
int * r;
unsigned long *counter(void);   /* for a function, the * is part of the return type */
char *name(int *, char **argv); /* unnamed: the stars alone, int * */

char *name(int *id, char **argv)
{
    char *s = "hi";

    return s;
}
