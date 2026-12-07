/* expect: expected ')', found ';' */
/* the [3] is read inside the parentheses, which never close */
int (*p[3];
