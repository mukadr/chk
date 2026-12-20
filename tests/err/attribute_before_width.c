/* options: -std=gnu11 */
/* expect: expected ';', found ':' */
/* A member's attributes come after its width, if it has one, as GCC reads them. */
struct S {
    int b __attribute__((packed)) : 3;
};
