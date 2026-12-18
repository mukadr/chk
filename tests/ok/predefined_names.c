/* Only the names C predefines are reserved from #define and #undef. */
#define __MY_MACRO__ 1      /* a name like theirs is fine */
#undef __MY_MACRO__
#define __STDC_X 1          /* and so is one that starts like theirs */
#undef __STDC_X
#define DEFINED 1           /* case matters */
#if 0
#define __STDC__ 2          /* a skipped group isn't carried out */
#undef defined
#endif
int x;
