/* options: -std=gnu11 */
/* GNU C takes a ';' that ends no declaration, at file scope, as the kernel's KCFI_REFERENCE(f); leaves one, and among a struct's members. */
;
int x;;
struct S { int a;; ; int b; };
struct T { ; };
