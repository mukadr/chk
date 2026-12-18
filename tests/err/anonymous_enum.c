/* expect: a member needs a name, unless it is a struct or union with no tag */
/* an enum has no members to lend */
struct S {
    enum { A, B };
};
