/* expect: a member needs a name, unless it is a struct or union with no tag */
/* an int can't be an anonymous member */
struct S {
    int;
};
