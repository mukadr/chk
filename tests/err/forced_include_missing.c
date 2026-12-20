/* options: -include no_such_header.h */
/* expect: can't open "no_such_header.h" of -include */
/* A -include file that isn't there, in the directory chk runs in nor a -I one. */
int x;
