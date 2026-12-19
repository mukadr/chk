/* expect: 'Q' undeclared */
void *p = (struct C { char c[Q]; } *) 0;
