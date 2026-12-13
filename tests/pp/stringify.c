/* '#' before a parameter makes a string literal that spells the argument. */
#define STR(x) #x
#define XSTR(x) STR(x)
#define ONE 1
char *a = STR(hello);
char *b = STR(  a   +    b  );      /* whitespace inside becomes one space, around it none */
char *c = STR(a+b);                 /* no whitespace, no space */
char *d = STR();                    /* an empty argument is an empty string */
char *e = STR(ONE);                 /* the argument is not expanded: "ONE" */
char *f = XSTR(ONE);                /* unless it went through another macro first: "1" */
char *g = STR("a\n");               /* '"' and '\' in a string are escaped */
char *h = STR('"');                 /* and in a character constant */
char *i = STR(f(x,
              y));                  /* a newline is whitespace too */
#define BOTH(x) x #x
char *j = BOTH(ONE);                /* the same parameter expanded and not */
#define HASH # 2
int k = HASH;                       /* in an object-like macro '#' is just a token */
