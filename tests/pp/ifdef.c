/* #ifdef keeps its lines if the name is a macro, #ifndef if it isn't. */
#define YES
#ifdef YES
int a;
#endif
#ifdef NO
int b;
#endif
#ifndef NO
int c;
#endif
#ifndef YES
int d;
#endif
#ifdef NO
#define HIDDEN 1        /* a directive in a skipped group is not carried out */
#bogus                  /* nor is it an error */
#ifdef YES              /* but this one takes the next #endif for itself */
int e;
#endif
int f;                  /* so this is still skipped */
#if 1 +                 /* #if counts too, whatever follows it */
#endif
#
#endif
int g = HIDDEN;
#ifdef NO               /* skipped text needn't be C */
don't @ 08 "open
/* an #endif in a comment is none:
#endif
*/
'\
#endif
/* nor is the one above, joined to the line before it; and the next line starts no comment: */
"\"/*"
#endif
int h;                  /* if it did, the comment would end here */
#define ID(x) x
int i = ID(1
#ifdef NO
    + 2
#endif
    + 3);               /* directives work between the lines of a call */
#ifndef GUARD
#define GUARD           /* an include guard: the name is looked up once, at the #ifndef */
int j;
#endif
#ifdef NO
don't                   /* a quote left open ends with its line, so the #endif is seen */
#endif
int k;
