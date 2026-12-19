/* expect: member 'a' is declared twice in one struct: the first is on line 3 */
struct S {
    int a;
    long a;
};
