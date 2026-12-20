/* options: -std=gnu11 */
/* GNU C: attributes after struct, union or enum are the type's, which its node keeps; where the type is only named, GCC ignores them, and so does chk. */
struct __attribute__((packed)) S {      /* the struct's own attribute */
    char c;
    int i;
};
union __attribute__((aligned(8))) U { int i; };
enum __attribute__((packed)) E { A, B };
struct __attribute__((packed)) {        /* an untagged one too */
    char c;
} anon;
struct __attribute__((packed)) T;       /* a declaration of the tag alone */
struct __attribute__((packed)) S *p;    /* only naming it: ignored, as GCC does */
