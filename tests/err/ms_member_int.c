/* options: -fms-extensions */
/* expect: a member needs a name, unless it is a struct or union with no tag */
/* -fms-extensions makes only a struct or union an anonymous member: an int with no name declares nothing. */
struct S {
    int;
};
