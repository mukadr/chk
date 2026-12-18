/* expect: a member needs a name, unless it is a struct or union with no tag */
/* with a tag, struct T { ... }; would declare the tag, and no member */
struct S {
    struct T { int a; };
};
