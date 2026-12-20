/* options: -U__STDC__ */
/* expect: can't #undef '__STDC__': C predefines it */
/* -U follows #undef's rules: what C predefines stays. */
int x;
