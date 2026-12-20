/* options: -std=gnu11 */
/* expect: _Alignof can't be applied to an incomplete type */
/* An expression other than a name needs a complete type, as a type name does. */
struct S;
struct S *p;
int a = __alignof__(*p);
