/* expect: an array of incomplete type 'struct S' */
void *q = (struct S (*)[2]) 0;
