/* expect: member 'a' is declared twice in one struct: the first is on line 3 */
struct S {
    int a;
    union { int a; };           /* an anonymous union's members are S's */
};
