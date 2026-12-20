/* expect: 'f' is a member of function type, which C doesn't allow */
typedef int F(void);
union U { int n; F f; };
