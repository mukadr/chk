/* options: -std=gnu11 */
/* In GNU C a parameter whose type is a transparent union takes what one of its members would, as GCC has it: the type of a member, or for a pointer member a null pointer constant, a void *, or a pointer with fewer qualifiers. The kernel's release_pages takes pages or folios so. The attribute may be on a typedef, or after the union's keyword. */
struct page;
struct folio;
typedef union {
    struct page **pages;
    struct folio **folios;
} release_pages_arg __attribute__ ((__transparent_union__));
void release_pages(release_pages_arg, int nr);
union __attribute__((transparent_union)) number { const int *p; long l; };
void take(union number);
struct page **pages;
struct folio **folios;
void *opaque;
int *plain;
void f(void)
{
    release_pages(pages, 1);
    release_pages(folios, 1);
    release_pages(0, 1);                                        /* a null pointer constant */
    release_pages(opaque, 1);                                   /* a void * */
    release_pages((release_pages_arg){ .pages = pages }, 1);    /* the union itself */
    take(plain);                                                /* adds a const */
    take(5L);
}
