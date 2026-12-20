/* expect: expected ';', found '*' */
/* In C, __seg_gs is a name, as chk takes GCC's keywords (see step 211). */
int __seg_gs *p;
