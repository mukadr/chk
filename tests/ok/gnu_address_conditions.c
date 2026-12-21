/* options: -std=gnu11 */
/* In GNU C an address may be the condition of ?:, !, && or || in a static initializer, as GCC folds it: a pointer made of an integer is true if the integer isn't 0, and any other address is true. The kernel's SIP_HDR tests a string or NULL so, and only the arm taken must be a constant. */
#define NULL ((void *)0)
#define LEN(s) ((s) ? sizeof(s) - 1 : 0)
extern int bad;
int g;
void fn(void);
struct header { const char *name; unsigned len; const char *cname; unsigned clen; };
static const struct header headers[] = {
    { "CSeq", sizeof("CSeq") - 1, NULL, LEN(NULL) },
    { "From", sizeof("From") - 1, "f", LEN("f") },
};
static int object = &g ? 1 : bad;
static int function = fn ? 1 : bad;
static int null = (void *)0 ? bad : 2;
static int five = (void *)5 ? 5 : bad;
static int none = !"f";
static int both = "f" && (void *)1;
static int either = "f" || bad;
static int neither = NULL && bad;
