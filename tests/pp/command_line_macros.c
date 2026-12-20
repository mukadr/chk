/* options: --target=x86_64-linux -DA -DB=2 -DC= -DF(x)=x+1 -DG=1 -UG -DD=3 -UD -D D=4 -U __x86_64__ */
/* -D and -U act in order, after the predefined macros: -DA is 1, -DC= is empty, a later -U undoes a -D, and -D after -U defines again. */
A B [C] F(2) G D
#ifdef __x86_64__
the target's macro is still there
#else
-U took away a predefined macro
#endif
