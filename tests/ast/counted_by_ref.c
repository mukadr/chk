/* options: -std=gnu11 */
/* GNU C's __builtin_counted_by_ref of a member that is an array or a pointer is a pointer to the member its counted_by attribute names, or a void * if it has none, as GCC 16 has it: the kernel's __set_flex_counter stores the count through it, and picks the void * case out with _Generic. */
struct F { unsigned char n; int a[] __attribute__((__counted_by__(n))); } *p;
enum { EIGHT = 8 };
struct G { int m; int b[] __attribute__((aligned(EIGHT))); } *q;      /* another attribute counts nothing */
struct H { struct { long len; }; char *buf __attribute__((counted_by(len))); } h;
#define __set_flex_counter(FAM, COUNT) \
    (*_Generic(__builtin_counted_by_ref(FAM), void *: &(unsigned long){ 0 }, default: __builtin_counted_by_ref(FAM)) = (COUNT))
void f(void)
{
    __set_flex_counter(p->a, 3);        /* p->n = 3 */
    __set_flex_counter(q->b, 3);        /* nothing to count with */
    *__builtin_counted_by_ref(h.buf) = 4;   /* a pointer counted, by a member of an anonymous struct */
}
_Static_assert(__builtin_types_compatible_p(typeof(__builtin_counted_by_ref(p->a)), unsigned char *), "");
_Static_assert(__builtin_types_compatible_p(typeof(__builtin_counted_by_ref(q->b)), void *), "");
