/* options: -std=gnu11 */
/* GNU C: an enumerator's attributes come after its name and before its value, as GLib marks a deprecated one. */
enum E {
    A __attribute__((deprecated)) = 1 << 2,
    B __attribute__((unused, deprecated("use C"))),     /* with no value: one more than A's */
    C __attribute__(()) __attribute__((unused)) = B,
    D
} __attribute__((packed));                              /* the enum's, not D's */
