/* expect: expected ';', found '#' */
/* a '#' that doesn't start a line is no directive: the parser gets it, and rejects it */
int x # ;
