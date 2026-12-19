/* expect: an array of incomplete type 'struct S' */
int n = sizeof (struct S[2]);
