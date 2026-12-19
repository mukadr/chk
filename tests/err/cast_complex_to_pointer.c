/* expect: a pointer and a floating number can't be cast to each other */
float _Complex z;
void g(void) { (char *) z; }        /* a complex number is a floating one too */
