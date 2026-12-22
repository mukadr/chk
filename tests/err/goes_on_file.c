/* expect: expected ';', found 'b' */
/* expect: expected ')', found 'y' */
/* expect: expected type, found 'unknown_t' */
/* expect: expected ';', found 'int' */
/* expect: expected ';', found 'c' */
/* expect: expected identifier, found '5' */
/* expect: expected identifier, found '=' */
/* expect: expected type, found '}' */
/* expect: expected expression, found '}' */
/* expect: expected type, found 'last' */
/* chk goes on after a syntax error at the next declaration or member, and prints no error that only follows */
int a b;
/* the body of a function whose declarator has an error is passed over, whatever is in it */
int f(int x y) { if (x) { return 1; } ))) }
/* the name a typedef was to declare is taken as a type from there on */
typedef unknown_t T;
T t;
int g(T, T *);
/* with no ';', the next line starts the next declaration */
int no_semicolon
int d;
struct S {
    int b c;
    int fine;
    int 5;
    struct { int inner; } s;
};
struct S s;
enum E { A, B, = };
/* one '}' too many */
int h(void) { return 0; } }
/* and more of them, which only follow from it */
}
}
int i[] = { 1, 2, };
int j[] = { 1, { 2, + }, 3 };
int k;
last x;
