/* expect: '#ifndef' without '#endif' */
/* this group is kept, so the end of the file is found while reading it, not while skipping */
#ifndef A
int x;
