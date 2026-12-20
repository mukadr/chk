/* expect: 'a' has static or a qualifier in brackets, which only a parameter's outermost array can have */
struct S { int a[static 3]; };
