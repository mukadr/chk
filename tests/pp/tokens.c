/* chk -E prints the tokens, each source line on a line of its own. */
int   x  =1+2 ;     // spacing becomes one space where there was any, none where there was none

int/* a comment is a space */y;
int z /* a comment over two lines
         doesn't start a line */ = 3;
char *s = "a  string keeps   its spaces";
int long_\
name;   /* a spliced line is one line */
    int indented;
f(a,b)
