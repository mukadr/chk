/* expect: sizeof can't be applied to a bit-field */
struct B { int w : 3; } *bp;
unsigned long n = sizeof (bp->w);   /* the parentheses make no node of their own */
