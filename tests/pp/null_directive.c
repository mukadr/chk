/* A '#' that starts a line begins a directive; alone, it is the null directive, and does nothing. */
#
int x;
   #        /* indented, and with a comment after it */
int y;
# // a line comment after it
int a # b;      /* a '#' that doesn't start a line is an ordinary token */
/* a comment before it on the line */ #
int z;
